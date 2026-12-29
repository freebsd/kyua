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

/^\t *\t/ {
    warn("Continuation lines must use a single tab");
}

/mkdir.*-p/ {
    warn("Use $(MKDIR_P) instead of mkdir -p");
}

END {
    if (skip)
        warn("Missing NOLINTEND");
    if (error)
        exit 1
}
