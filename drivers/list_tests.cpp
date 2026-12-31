// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include "drivers/list_tests.hpp"
#include "engine/exceptions.hpp"
#include "engine/filters.hpp"
#include "engine/kyuafile.hpp"
#include "engine/scanner.hpp"
#include "engine/scheduler.hpp"
#include "model/test_program.hpp"
#include "utils/optional.ipp"

namespace config = utils::config;
namespace fs = utils::fs;
namespace scheduler = engine::scheduler;

using utils::optional;

/// Pure abstract destructor.
drivers::list_tests::base_hooks::~base_hooks(void)
{
}

/// Executes the operation.
///
/// \param kyuafile_path The path to the Kyuafile to be loaded.
/// \param build_root If not none, path to the built test programs.
/// \param filters The test case filters as provided by the user.
/// \param user_config The end-user configuration properties.
/// \param hooks The hooks for this execution.
///
/// \returns A structure with all results computed by this driver.
drivers::list_tests::result
drivers::list_tests::drive(const fs::path& kyuafile_path,
                           const optional<fs::path> build_root,
                           const std::set<engine::test_filter>& filters,
                           const config::tree& user_config, base_hooks& hooks)
{
    scheduler::scheduler_handle handle = scheduler::setup();

    const engine::kyuafile kyuafile =
        engine::kyuafile::load(kyuafile_path, build_root, user_config, handle);

    engine::scanner scanner(kyuafile.test_programs(), filters);

    while (!scanner.done()) {
        const optional<engine::scan_result> result = scanner.yield();
        INV(result);
        hooks.got_test_case(*result.get().first, result.get().second);
    }

    handle.cleanup();

    return result(scanner.unused_filters());
}
