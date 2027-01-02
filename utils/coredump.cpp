// Copyright 2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#include "utils/coredump.ipp"

#if defined(HAVE_CONFIG_H)
#include "config.h"
#endif

#if __has_include(<sys/corectl.h>)
#include <sys/param.h>
#include <sys/corectl.h>

#include <unistd.h>
#endif
#if defined(HAVE_SYSCTLBYNAME) && defined(HAVE_SYS_SYSCTL_H)
#include <sys/types.h>
#include <sys/param.h>
#include <sys/sysctl.h>
#endif

#include <fstream>
#include <utility>

#include "utils/sanity.hpp"

namespace utils::coredump {
core_dump_config::core_dump_config(core_dump_mode mode_, std::string pattern_,
                                   std::vector<core_candidate> paths_) :
    mode(mode_),
    pattern(std::move(pattern_)),
    paths(std::move(paths_))
{
}

/// \param pattern Original setting, if available for diagnostics.
/// \return The historical search order for an unknown policy.
core_dump_config
core_dump_config::unknown_config(std::string pattern)
{
    return { core_dump_mode::unknown, std::move(pattern),
             match_core_rules(legacy_rules, std::nullopt) };
}

/// \param rules Rules whose pattern strings must outlive the result.
/// \param pattern System file name pattern.
/// \return Matching paths, or unsupported mode if no rule matches.
core_dump_config
core_dump_config::file_config(std::span<const core_rule> rules,
                              std::string pattern)
{
    auto paths = match_core_rules(rules, pattern);
    const auto mode = paths.empty() ? core_dump_mode::unsupported :
                                      core_dump_mode::file;
    return { mode, std::move(pattern), std::move(paths) };
}

namespace {

/// \param path Path to a procfs setting.
/// \return The first line without its newline, or std::nullopt on failure.
std::optional<std::string>
read_setting(const char* path)
{
    std::ifstream input(path);
    std::string value;
    if (!std::getline(input, value) || input.bad())
        return std::nullopt;
    return value;
}

/// Returns std::nullopt if the PID suffix setting cannot be determined.
std::optional<bool>
read_core_uses_pid()
{
    const auto value = read_setting("/proc/sys/kernel/core_uses_pid");
    if (value == "0" || value == "1")
        return *value == "1";
    return std::nullopt;
}

/// \param config Pattern key, optional enable switch and naming rules.
/// \return The BSD policy, or an unknown policy if a query fails.
core_dump_config
read_sysctl_config([[maybe_unused]] const platform_config& config)
{
#if defined(HAVE_SYSCTLBYNAME) && defined(HAVE_SYS_SYSCTL_H)
    if (config.enabled_key) {
        int enabled;
        size_t size = sizeof(enabled);
        if (::sysctlbyname(config.enabled_key, &enabled, &size, nullptr, 0) !=
                0 ||
            size != sizeof(enabled))
            return core_dump_config::unknown_config();
        if (!enabled)
            return { core_dump_mode::disabled, {}, {} };
    }
    char pattern[MAXPATHLEN + 1];
    size_t length = sizeof(pattern);
    if (::sysctlbyname(config.pattern_key, pattern, &length, nullptr, 0) != 0 ||
        length == 0 || pattern[length - 1] != '\0')
        return core_dump_config::unknown_config();
    return core_dump_config::file_config(config.rules, pattern);
#else
    return core_dump_config::unknown_config();
#endif
}

/// \param config Per-process naming rules.
/// \return The inherited per-process policy. Global dumps are unsupported.
core_dump_config
read_corectl_config([[maybe_unused]] const platform_config& config)
{
#if __has_include(<sys/corectl.h>)
    const int options = ::core_get_options();
    if (options == -1)
        return core_dump_config::unknown_config();
    if (!(options & CC_PROCESS_PATH)) {
        if (options & CC_GLOBAL_PATH)
            return { core_dump_mode::unsupported, {}, {} };
        return { core_dump_mode::disabled, {}, {} };
    }
    char pattern[MAXPATHLEN];
    if (::core_get_process_path(pattern, sizeof(pattern), ::getpid()) == -1)
        return core_dump_config::unknown_config();
    return core_dump_config::file_config(config.rules, pattern);
#else
    return core_dump_config::unknown_config();
#endif
}

} // anonymous namespace

std::vector<core_candidate>
match_core_rules(std::span<const core_rule> rules,
                 std::optional<std::string_view> system_pattern)
{
    std::vector<core_candidate> result;
    for (const auto& rule : rules) {
        if (rule.system_pattern == system_pattern)
            result.push_back(rule.candidate);
    }
    return result;
}

std::string
lookup_failure(const core_dump_config& config)
{
    using enum core_dump_mode;
    switch (config.mode) {
    case file:
        return "Cannot find a core file matching the system pattern '" +
            config.pattern + "'";
    case disabled:
        return "Core dumps are disabled by the system configuration";
    case external_handler:
        return "The kernel forwards core dumps to an external handler";
    case unsupported:
        if (config.pattern.empty())
            return "Unsupported core dump configuration";
        return "Unsupported core file pattern: '" + config.pattern + "'";
    case unknown:
        return "Cannot determine the core dump configuration or find a core "
               "file in the usual locations";
    }
    UNREACHABLE;
}

core_dump_config
linux_config(std::string pattern, std::optional<bool> uses_pid)
{
    if (pattern.starts_with('|') || pattern.starts_with('@'))
        return { core_dump_mode::external_handler, std::move(pattern), {} };
    if (pattern == "core" && !uses_pid.has_value())
        return core_dump_config::unknown_config(std::move(pattern));

    const auto& rules = uses_pid.value_or(false) ? linux_pid_rules :
                                                   linux_rules;
    return core_dump_config::file_config(rules, std::move(pattern));
}

core_dump_config
get_core_dump_config()
{
    constexpr auto config = get_platform_config(current_os);
    static_assert(config.pattern_key != nullptr ||
                  config.source == config_source::corectl ||
                  config.source == config_source::unknown);
    switch (config.source) {
    case config_source::procfs: {
        const auto pattern = read_setting(config.pattern_key);
        if (!pattern)
            return core_dump_config::unknown_config();
        return linux_config(*pattern, read_core_uses_pid());
    }
    case config_source::sysctl:
        return read_sysctl_config(config);
    case config_source::corectl:
        return read_corectl_config(config);
    case config_source::fixed:
        return core_dump_config::file_config(config.rules, config.pattern_key);
    case config_source::unknown:
        return core_dump_config::unknown_config();
    }
    return core_dump_config::unknown_config();
}

} // namespace utils::coredump
