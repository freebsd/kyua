// Copyright 2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

/// \file utils/platform.hpp
/// Identifies the operating system targeted by the compiler.

#if !defined(UTILS_PLATFORM_HPP)
#define UTILS_PLATFORM_HPP

namespace utils {

/// Operating systems recognized by Kyua.
enum class operating_system {
    os_linux,
    os_freebsd,
    os_openbsd,
    os_netbsd,
    os_dragonflybsd,
    os_macos,
    os_sunos,   ///< SunOS targets, including illumos.
    os_unknown, ///< No recognized target OS macro.
};

/// Target operating system as identified by the compiler.
inline constexpr operating_system current_os =
#if defined(__linux__)
    operating_system::os_linux;
#elif defined(__FreeBSD__)
    operating_system::os_freebsd;
#elif defined(__OpenBSD__)
    operating_system::os_openbsd;
#elif defined(__NetBSD__)
    operating_system::os_netbsd;
#elif defined(__DragonFly__)
    operating_system::os_dragonflybsd;
#elif defined(__APPLE__) && defined(__MACH__)
    operating_system::os_macos;
#elif defined(__SunOS__) || (defined(__sun) && defined(__SVR4))
    operating_system::os_sunos;
#else
    operating_system::os_unknown;
#endif

} // namespace utils

#endif // !defined(UTILS_PLATFORM_HPP)
