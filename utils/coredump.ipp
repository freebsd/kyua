// Copyright 2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

/// \file utils/coredump.ipp
/// Defines the core file search tables and compile-time platform selection.

#if !defined(UTILS_COREDUMP_IPP)
#define UTILS_COREDUMP_IPP

#include <array>

#include "utils/coredump.hpp"

namespace utils::coredump {

using enum core_directory;

/// Fallback search order when Kyua cannot determine the system policy.
inline constexpr auto legacy_rules = std::to_array<core_rule>({
    { std::nullopt, { "%N.core", work_directory } },
    { std::nullopt, { "%N.core", program_directory } },
    { std::nullopt, { "core.%P", work_directory } },
    { std::nullopt, { "/cores/core.%P", work_directory } },
});

// TODO: Consider Lua if we need to extend rules without rebuilding.
// A sketch of two ordered rules for FreeBSD after preprocessing:
//   { "%N.core", { "%N.core", "work_directory" } },
//   { "%N.core", { "%N.core", "program_directory" } },
// This would at least require loading and validating rules at runtime.

/// Linux patterns with kernel.core_uses_pid disabled.
inline constexpr auto linux_rules = std::to_array<core_rule>({
    { "core", { "core", work_directory } },
    { "core.%p", { "core.%P", work_directory } },
    { "/cores/core.%p", { "/cores/core.%P", work_directory } },
});

/// Linux patterns with kernel.core_uses_pid enabled.
inline constexpr auto linux_pid_rules = std::to_array<core_rule>({
    { "core", { "core.%P", work_directory } },
    { "core.%p", { "core.%P", work_directory } },
    { "/cores/core.%p", { "/cores/core.%P", work_directory } },
});

/// FreeBSD / OpenBSD / DragonFly BSD rules.
inline constexpr auto freebsd_rules = std::to_array<core_rule>({
    { "%N.core", { "%N.core", work_directory } },
    { "%N.core", { "%N.core", program_directory } },
    { "/cores/core.%P", { "/cores/core.%P", work_directory } },
});

/// NetBSD rules.
inline constexpr auto netbsd_rules = std::to_array<core_rule>({
    { "%n.core", { "%N.core", work_directory } },
    { "%n.core", { "%N.core", program_directory } },
});

/// Default macOS core file location.
inline constexpr auto macos_rules = std::to_array<core_rule>({
    { "/cores/core.%P", { "/cores/core.%P", work_directory } },
});

/// illumos.
inline constexpr auto illumos_rules = std::to_array<core_rule>({
    { "core", { "core", work_directory } },
});

/// Selects a configuration reader for OS.
///
/// \param os Target operating system.
///
/// \return The reader, its keys and the rules for this OS.
constexpr platform_config
get_platform_config(operating_system os)
{
    using enum operating_system;

    switch (os) {
    case os_linux:
        return { config_source::procfs,
                 "/proc/sys/kernel/core_pattern",
                 nullptr,
                 {} };
    case os_freebsd:
    case os_dragonflybsd:
        return { config_source::sysctl, "kern.corefile", "kern.coredump",
                 freebsd_rules };
    case os_netbsd:
        return { config_source::sysctl, "kern.defcorename", nullptr,
                 netbsd_rules };
    case os_macos:
        return { config_source::sysctl, "kern.corefile", "kern.coredump",
                 macos_rules };
    case os_openbsd:
        return { config_source::fixed, "%N.core", nullptr, freebsd_rules };
    case os_sunos:
        return { config_source::corectl, nullptr, nullptr, illumos_rules };
    case os_unknown:
        return {};
    }
    return {};
}

} // namespace utils::coredump

#endif // !defined(UTILS_COREDUMP_IPP)
