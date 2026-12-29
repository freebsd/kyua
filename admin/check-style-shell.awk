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

/^[ \t]*#/ {
    next
}

/basename[ \t]+/ {
    warn("Use parameter expansion instead of basename");
}

/if[ \t]+(test|![ \t]+test)/ {
    warn("Use [ instead of test");
}

/if.*;[ \t]*fi$/ {
    warn("Avoid using a single-line if conditional");
}

END {
    if (skip)
        warn("Missing NOLINTEND");
    if (error)
        exit 1
}
