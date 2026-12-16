// Copyright 2026 The Kyua Authors.
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are
// met:
//
// * Redistributions of source code must retain the above copyright
//   notice, this list of conditions and the following disclaimer.
// * Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the
//   documentation and/or other materials provided with the distribution.
// * Neither the name of Google Inc. nor the names of its contributors
//   may be used to endorse or promote products derived from this software
//   without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

/// \file utils/process/executor_pid_test.cpp
/// Tests cleanup recovery and context isolation on simulated PID reuse.

#include <sys/wait.h>

#include <atf-c++.hpp>
#include <filesystem>
#include <fstream>
#include <signal.h>
#include <unistd.h>

#include "utils/datetime.hpp"
#include "utils/fs/exceptions.hpp"
#include "utils/fs/path.hpp"
#include "utils/process/executor.ipp"
#include "utils/process/status.hpp"
#include "utils/process/system.hpp"
#include "utils/signals/interrupts.hpp"

namespace executor = utils::process::executor;
namespace fs = std::filesystem;

namespace {

constexpr char old_context_marker[] = "old-context-marker";
constexpr char old_stdout[] = "old stdout";
constexpr char old_stderr[] = "old stderr";
const utils::datetime::delta timeout(60, 0);

/// Temporarily hides a subprocess control directory to make cleanup fail.
///
/// exit_handle::cleanup() fails when it tries to open the original path.
/// Restoring the path lets the test retry cleanup or leave the directory for
/// the executor's final cleanup.
class scoped_directory_rename {
    /// Original path expected by the runner.
    const fs::path original;
    /// Temporary path used while cleanup is expected to fail.
    const fs::path moved;
    /// Whether the directory still needs to be restored.
    bool renamed = false;

public:
    /// Prepares the paths without renaming the directory.
    explicit scoped_directory_rename(const fs::path& directory) :
        original(directory),
        moved(directory.string() + ".moved")
    {
    }

    scoped_directory_rename(const scoped_directory_rename&) = delete;
    scoped_directory_rename& operator=(const scoped_directory_rename&) = delete;

    void rename()
    {
        fs::rename(original, moved);
        renamed = true;
    }

    void restore()
    {
        fs::rename(moved, original);
        renamed = false;
    }

    /// Attempts restoration if the directory is still renamed.
    ~scoped_directory_rename()
    {
        if (renamed) {
            std::error_code error;
            fs::rename(moved, original, error);
        }
    }
};

/// Writes distinctive output and a marker into the previous process's context.
///
/// \param exited Context whose files should reveal accidental reuse.
void
populate_old_context(const executor::exit_handle& exited)
{
    std::ofstream(exited.stdout_file().str()) << old_stdout;
    std::ofstream(exited.stderr_file().str()) << old_stderr;
    std::ofstream(fs::path(exited.work_directory().str()) / old_context_marker)
        << "old";
}

/// PID of a real child kept waitable throughout simulated registration.
pid_t reserved_pid;

/// Simulates fork returning the reserved PID after its previous use.
pid_t
reuse_reserved_pid()
{
    // A real wait would unregister the old PID. Keep the child waitable to
    // reserve its PID, but reproduce that bookkeeping before fork_files()
    // registers it again. fork_files() already inhibits interrupt signals.
    utils::signals::remove_pid_to_kill(reserved_pid);
    return reserved_pid;
}

/// Temporarily substitutes fork to simulate registration of a reused PID.
class scoped_pid_reuse {
    /// System call implementation to restore when the guard is destroyed.
    decltype(utils::process::detail::syscall_fork) original;

public:
    /// Installs the fork substitute for the reserved child PID.
    ///
    /// \param pid PID of a child that has not yet been collected by wait().
    explicit scoped_pid_reuse(pid_t pid) :
        original(utils::process::detail::syscall_fork)
    {
        reserved_pid = pid;
        utils::process::detail::syscall_fork = reuse_reserved_pid;
    }

    ~scoped_pid_reuse()
    {
        utils::process::detail::syscall_fork = original;
    }
};

} // anonymous namespace

ATF_TEST_CASE(cleanup_failure_retry);
ATF_TEST_CASE_HEAD(cleanup_failure_retry)
{
    set_md_var("descr",
               "Tests that cleanup can be retried after a directory removal "
               "failure without losing the subprocess state");
}
ATF_TEST_CASE_BODY(cleanup_failure_retry)
{
    static constexpr char cleanup_marker[] = "cleanup-marker";
    static constexpr char cleanup_marker_contents[] = "preserved";

    auto runner = executor::setup();
    const auto child_exec = runner.spawn(
        [](const utils::fs::path&) {
            std::ofstream(cleanup_marker) << cleanup_marker_contents;
            ::_exit(0);
        },
        timeout, utils::none);

    auto child_exit = runner.wait(child_exec);

    // The child completed normally.
    ATF_REQUIRE(child_exit.status());
    ATF_REQUIRE(child_exit.status().get().exited());
    ATF_REQUIRE_EQ(0, child_exit.status().get().exitstatus());

    const fs::path original = child_exit.control_directory().str();
    scoped_directory_rename directory(original);

    // A missing control directory causes cleanup to fail without losing state.
    ATF_REQUIRE(fs::is_directory(original));
    directory.rename();
    ATF_REQUIRE(!fs::exists(original));
    ATF_REQUIRE_THROW(utils::fs::system_error, child_exit.cleanup());
    directory.restore();

    // Restoring the path exposes the original file with its contents unchanged.
    const fs::path work_directory = child_exit.work_directory().str();
    ATF_REQUIRE(atf::utils::compare_file(
        (work_directory / cleanup_marker).string(), cleanup_marker_contents));

    // Retrying cleanup removes the subprocess state successfully.
    ATF_REQUIRE(fs::is_directory(original));
    child_exit.cleanup();
    ATF_REQUIRE(!fs::exists(original));

    // No leftover state prevents the executor from removing its root directory.
    const fs::path root = runner.root_work_directory().str();
    ATF_REQUIRE(fs::is_directory(root));
    runner.cleanup();
    ATF_REQUIRE(!fs::exists(root));
}

ATF_TEST_CASE(spawn_pid_collision);
ATF_TEST_CASE_HEAD(spawn_pid_collision)
{
    set_md_var("descr",
               "Tests that spawn replaces a stale context on a simulated PID "
               "collision and preserves the old directory for final cleanup");
}
ATF_TEST_CASE_BODY(spawn_pid_collision)
{
    auto runner = executor::setup();

    const auto old_exec = runner.spawn(
        [](const utils::fs::path&) { ::_exit(0); }, timeout, utils::none);

    // Keep the real child waitable to reserve its PID.
    siginfo_t info{};
    ATF_REQUIRE_EQ(0,
                   ::waitid(P_PID, old_exec.pid(), &info, WEXITED | WNOWAIT));
    ATF_REQUIRE_EQ(old_exec.pid(), info.si_pid);

    const fs::path old_directory = old_exec.control_directory().str();
    const fs::path old_marker = fs::path(old_exec.work_directory().str()) /
        old_context_marker;
    scoped_directory_rename directory(old_directory);
    {
        auto old_exit = runner.reap(old_exec.pid());
        populate_old_context(old_exit);
        ATF_REQUIRE(fs::is_regular_file(old_marker));
        directory.rename();
        ATF_REQUIRE(!fs::exists(old_directory));
        ATF_REQUIRE_THROW(utils::fs::system_error, old_exit.cleanup());
        // Destruction retries cleanup while the directory is still missing,
        // leaving the old registration in the runner.
    }
    directory.restore();
    ATF_REQUIRE(fs::is_directory(old_directory));

    const auto new_exec = [&] {
        scoped_pid_reuse reuse(old_exec.pid());
        // The fork substitute must bypass this hook! Execution would make
        // the expected zero exit status fail.
        const auto unexpected_child = [](const utils::fs::path&) {
            ::_exit(99);
        };
        return runner.spawn(unexpected_child, timeout, utils::none);
    }();

    // Registration reused the PID while selecting a different control
    // directory.
    ATF_REQUIRE_EQ(old_exec.pid(), new_exec.pid());
    ATF_REQUIRE(fs::path(new_exec.control_directory().str()) != old_directory);

    auto new_exit = runner.wait(new_exec);

    // The child completed normally.
    ATF_REQUIRE(new_exit.status());
    ATF_REQUIRE(new_exit.status().get().exited());
    ATF_REQUIRE_EQ(0, new_exit.status().get().exitstatus());

    // Waiting resolves the PID to the replacement context.
    ATF_REQUIRE_EQ(new_exec.control_directory(), new_exit.control_directory());
    ATF_REQUIRE_EQ(new_exec.work_directory(), new_exit.work_directory());
    ATF_REQUIRE_EQ(new_exec.stdout_file(), new_exit.stdout_file());
    ATF_REQUIRE_EQ(new_exec.stderr_file(), new_exit.stderr_file());

    // The replacement doesn't expose old stdout/stderr or old files.
    ATF_REQUIRE(atf::utils::compare_file(new_exit.stdout_file().str(), ""));
    ATF_REQUIRE(atf::utils::compare_file(new_exit.stderr_file().str(), ""));
    const fs::path work_directory = new_exit.work_directory().str();
    ATF_REQUIRE(fs::is_directory(work_directory));
    ATF_REQUIRE(!fs::exists(work_directory / old_context_marker));

    // Replacing the registration preserves the old files for later cleanup.
    ATF_REQUIRE(atf::utils::compare_file(old_exec.stdout_file().str(),
                                         old_stdout));
    ATF_REQUIRE(fs::is_regular_file(old_marker));

    // Cleaning the replacement must leave the stale directory intact.
    const fs::path new_directory = new_exit.control_directory().str();
    ATF_REQUIRE(fs::is_directory(new_directory));
    ATF_REQUIRE(fs::is_directory(old_directory));
    new_exit.cleanup();
    ATF_REQUIRE(!fs::exists(new_directory));
    ATF_REQUIRE(fs::is_directory(old_directory));

    // Final executor cleanup also removes directories from stale registrations.
    const fs::path root = runner.root_work_directory().str();
    ATF_REQUIRE(fs::is_directory(root));
    runner.cleanup();
    ATF_REQUIRE(!fs::exists(old_directory));
    ATF_REQUIRE(!fs::exists(root));
}

ATF_TEST_CASE(followup_pid_collision);
ATF_TEST_CASE_HEAD(followup_pid_collision)
{
    set_md_var(
        "descr",
        "Tests that spawn_followup uses the base context on a simulated "
        "PID collision and preserves the stale directory for final cleanup");
}
ATF_TEST_CASE_BODY(followup_pid_collision)
{
    auto runner = executor::setup();
    const auto base_exec = runner.spawn(
        [](const utils::fs::path&) { ::_exit(0); }, timeout, utils::none);
    auto base_exit = runner.wait(base_exec);
    ATF_REQUIRE(base_exit.status());
    ATF_REQUIRE(base_exit.status().get().exited());
    ATF_REQUIRE_EQ(0, base_exit.status().get().exitstatus());

    const auto old_exec = runner.spawn(
        [](const utils::fs::path&) { ::_exit(0); }, timeout, utils::none);

    // Keep the real child waitable to reserve its PID.
    siginfo_t info{};
    ATF_REQUIRE_EQ(0,
                   ::waitid(P_PID, old_exec.pid(), &info, WEXITED | WNOWAIT));
    ATF_REQUIRE_EQ(old_exec.pid(), info.si_pid);

    const fs::path old_directory = old_exec.control_directory().str();
    const fs::path old_marker = fs::path(old_exec.work_directory().str()) /
        old_context_marker;

    // Restore the path only after the exit handle is destroyed.
    scoped_directory_rename directory(old_directory);
    {
        auto old_exit = runner.reap(old_exec.pid());
        populate_old_context(old_exit);
        ATF_REQUIRE(fs::is_regular_file(old_marker));
        directory.rename();
        ATF_REQUIRE(!fs::exists(old_directory));
        ATF_REQUIRE_THROW(utils::fs::system_error, old_exit.cleanup());
        // Destruction retries cleanup while the directory is still missing,
        // leaving the old registration in the runner.
    }
    directory.restore();
    ATF_REQUIRE(fs::is_directory(old_directory));

    const auto new_exec = [&] {
        scoped_pid_reuse reuse(old_exec.pid());
        // The fork substitute must bypass this hook! Execution would make
        // the expected zero exit status fail.
        const auto unexpected_child = [](const utils::fs::path&) {
            ::_exit(99);
        };
        return runner.spawn_followup(unexpected_child, base_exit, timeout);
    }();

    // Registration reused the PID while selecting a different control
    // directory.
    ATF_REQUIRE_EQ(old_exec.pid(), new_exec.pid());
    ATF_REQUIRE(fs::path(new_exec.control_directory().str()) != old_directory);

    // Follow-up execution must retain the explicitly supplied base context.
    ATF_REQUIRE_EQ(base_exit.control_directory(), new_exec.control_directory());
    ATF_REQUIRE_EQ(base_exit.work_directory(), new_exec.work_directory());
    ATF_REQUIRE_EQ(base_exit.stdout_file(), new_exec.stdout_file());
    ATF_REQUIRE_EQ(base_exit.stderr_file(), new_exec.stderr_file());

    auto new_exit = runner.wait(new_exec);

    // The child completed normally.
    ATF_REQUIRE(new_exit.status());
    ATF_REQUIRE(new_exit.status().get().exited());
    ATF_REQUIRE_EQ(0, new_exit.status().get().exitstatus());

    // Waiting resolves the PID to the replacement context.
    ATF_REQUIRE_EQ(new_exec.control_directory(), new_exit.control_directory());
    ATF_REQUIRE_EQ(new_exec.work_directory(), new_exit.work_directory());
    ATF_REQUIRE_EQ(new_exec.stdout_file(), new_exit.stdout_file());
    ATF_REQUIRE_EQ(new_exec.stderr_file(), new_exit.stderr_file());

    // The replacement doesn't expose old stdout/stderr or old files.
    ATF_REQUIRE(atf::utils::compare_file(new_exit.stdout_file().str(), ""));
    ATF_REQUIRE(atf::utils::compare_file(new_exit.stderr_file().str(), ""));
    const fs::path work_directory = new_exit.work_directory().str();
    ATF_REQUIRE(fs::is_directory(work_directory));
    ATF_REQUIRE(!fs::exists(work_directory / old_context_marker));

    // Replacing the registration preserves the old files for later cleanup.
    ATF_REQUIRE(atf::utils::compare_file(old_exec.stdout_file().str(),
                                         old_stdout));
    ATF_REQUIRE(fs::is_regular_file(old_marker));

    // The base handle still owns the shared directory after follow-up cleanup.
    const fs::path base_directory = base_exit.control_directory().str();
    ATF_REQUIRE(fs::is_directory(base_directory));
    ATF_REQUIRE(fs::is_directory(old_directory));
    new_exit.cleanup();
    ATF_REQUIRE(fs::is_directory(base_directory));
    ATF_REQUIRE(fs::is_directory(old_directory));

    // Only the last owner removes the shared directory.
    base_exit.cleanup();
    ATF_REQUIRE(!fs::exists(base_directory));
    ATF_REQUIRE(fs::is_directory(old_directory));

    // Final executor cleanup also removes directories from stale registrations.
    const fs::path root = runner.root_work_directory().str();
    ATF_REQUIRE(fs::is_directory(root));
    runner.cleanup();
    ATF_REQUIRE(!fs::exists(old_directory));
    ATF_REQUIRE(!fs::exists(root));
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, cleanup_failure_retry);
    ATF_ADD_TEST_CASE(tcs, spawn_pid_collision);
    ATF_ADD_TEST_CASE(tcs, followup_pid_collision);
}
