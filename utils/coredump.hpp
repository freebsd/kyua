// Copyright 2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

/// \file utils/coredump.hpp
/// Describes how Kyua maps system core dump settings to file names.

#if !defined(UTILS_COREDUMP_HPP)
#define UTILS_COREDUMP_HPP

#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "utils/platform.hpp"

namespace utils::coredump {

/// Base directory for relative core file patterns.
enum class core_directory {
    /// Working directory in which Kyua started the test program.
    work_directory,
    /// Directory containing the executable, used as a historical fallback
    /// when the program path is absolute.
    program_directory,
};

/// One possible location of a core file.
struct core_candidate {
    /// FreeBSD-style pattern with `%N` for the program name, `%P` for
    /// the PID and `%%` for a literal percent sign.
    std::string_view pattern;
    /// Base for relative paths.
    core_directory directory;
};

/// Maps one system setting to one candidate.
struct core_rule {
    /// System pattern, or std::nullopt for unknown policies.
    std::optional<std::string_view> system_pattern;
    /// Template to expand after a match.
    core_candidate candidate;
};

/// System core dump policy.
enum class config_source { procfs, sysctl, corectl, fixed, unknown };

/// Rules to read the policy on a given platform.
struct platform_config {
    /// How to obtain the pattern on this platform.
    config_source source = config_source::unknown;
    /// Path, sysctl name, or literal pattern for a fixed source.
    /// Absent when the system API returns the pattern directly.
    const char* pattern_key = nullptr;
    /// Optional sysctl name controlling whether core dumps are enabled.
    const char* enabled_key = nullptr;
    /// Static rules.
    std::span<const core_rule> rules;
};

constexpr platform_config get_platform_config(operating_system);

/// Collects all matching candidates in search order.
///
/// \param rules Platform rules whose pattern strings must outlive the result.
/// \param system_pattern System pattern or std::nullopt for fallback.
///
/// \return An empty vector if no rule matches.
std::vector<core_candidate>
match_core_rules(std::span<const core_rule> rules,
                 std::optional<std::string_view> system_pattern);

/// How the system handles core dumps and whether Kyua can locate them.
enum class core_dump_mode {
    file,             ///< Search the configured candidates.
    disabled,         ///< Core dumps are explicitly disabled.
    external_handler, ///< The kernel forwards the dump to a handler.
    unsupported,      ///< The policy is known but no search rule applies.
    unknown, ///< The policy could not be determined. Try the legacy paths.
};

/// Snapshot of the core dump policy at lookup time.
struct core_dump_config {
    /// Reason for the selected search policy.
    core_dump_mode mode;
    /// Original system pattern for diagnostics, if available.
    std::string pattern;
    /// Search order. An empty list suppresses file lookup.
    std::vector<core_candidate> paths;

    core_dump_config(core_dump_mode, std::string, std::vector<core_candidate>);

    /// Returns the historical search order for an unknown policy.
    static core_dump_config unknown_config(std::string pattern = {});

    /// Returns matching paths, or unsupported mode if no rule matches.
    static core_dump_config file_config(std::span<const core_rule> rules,
                                        std::string pattern);
};

/// \param config Policy used for the unsuccessful lookup.
/// \return A diagnostic explaining why Kyua could not locate a core file.
std::string lookup_failure(const core_dump_config& config);

/// Classifies Linux settings before searching for a core file.
///
/// \param pattern Value of kernel.core_pattern.
/// \param uses_pid Value of kernel.core_uses_pid, if known.
///
/// \return The original pattern, its mode and any matching candidates.
core_dump_config linux_config(std::string pattern,
                              std::optional<bool> uses_pid);

/// Reads the host policy. A child may have overridden inherited settings.
///
/// \return The detected policy, with legacy paths if detection failed.
core_dump_config get_core_dump_config();

} // namespace utils::coredump

#endif // !defined(UTILS_COREDUMP_HPP)
