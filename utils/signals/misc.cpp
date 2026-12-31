// Copyright 2010-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include "utils/signals/misc.hpp"

#if defined(HAVE_CONFIG_H)
#include "config.h"
#endif

extern "C" {
#include <signal.h>
}

#include <cerrno>
#include <cstddef>

#include "utils/format/macros.hpp"
#include "utils/logging/macros.hpp"
#include "utils/signals/exceptions.hpp"

namespace signals = utils::signals;

/// Number of the last valid signal.
const int utils::signals::last_signo = LAST_SIGNO;

/// Resets a signal handler to its default behavior.
///
/// \param signo The number of the signal handler to reset.
///
/// \throw signals::system_error If there is a problem trying to reset the
///     signal handler to its default behavior.
void
signals::reset(const int signo)
{
    struct ::sigaction sa;
    sa.sa_handler = SIG_DFL;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (::sigaction(signo, &sa, NULL) == -1) {
        const int original_errno = errno;
        throw system_error(F("Failed to reset signal %s") % signo,
                           original_errno);
    }
}

/// Resets all signals to their default handlers.
///
/// \return True if all signals could be reset properly; false otherwise.
bool
signals::reset_all(void)
{
    bool ok = true;

    for (int signo = 1; signo <= signals::last_signo; ++signo) {
        if (signo == SIGKILL || signo == SIGSTOP) {
            // Don't attempt to reset immutable signals.
        } else {
            try {
                signals::reset(signo);
            } catch (const signals::error& e) {
#if defined(SIGTHR)
                if (signo == SIGTHR) {
                    // If FreeBSD's libthr is loaded, it prevents us from
                    // modifying SIGTHR (at least in 11.0-CURRENT as of
                    // 2015-01-28).  Skip failures for this signal if they
                    // happen to avoid this corner case.
                    continue;
                }
#endif
                LW(e.what());
                ok = false;
            }
        }
    }

    return ok;
}
