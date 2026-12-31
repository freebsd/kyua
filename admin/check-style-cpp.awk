# Copyright 2015-2026 The Kyua Authors.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause

function warn(msg) {
    print FILENAME "[" FNR "]: " msg > "/dev/stderr"
    error = 1
}

BEGIN {
    skip = 0
    error = 0
}

/NOLINTBEGIN/ {
    skip = 1
    next
}

/NOLINTEND/ {
    skip = 0
    next
}

/NOLINT/ {
    next
}

{
    if (skip)
        next
}

/#ifdef/ {
    warn("Undesired usage of #ifdef; use #if defined()")
}

/#ifndef/ {
    warn("Undesired usage of #ifndef; use #if !defined()")
}

/(^|[^[:alnum:]_])assert[ \t]*\(/ {
    warn("Use the macros in sanity.hpp instead of assert");
}

/#.*include.*assert/ {
    warn("Do not include assert.h nor cassert");
}

/std::endl/ {
    warn("Use \\n instead of std::endl");
}

/\/\*/ && ! /\*\// {
    warn("Do not use multi-line C-style comments");
}

END {
    if (skip)
        warn("Missing NOLINTEND");
    if (error)
        exit 1
}
