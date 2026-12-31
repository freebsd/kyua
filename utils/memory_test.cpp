// Copyright 2012-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#if defined(HAVE_CONFIG_H)
#include "config.h"
#endif

#include <atf-c++.hpp>
#include <cstring>

#include "utils/memory.hpp"
#include "utils/units.hpp"

namespace units = utils::units;

ATF_TEST_CASE_WITHOUT_HEAD(physical_memory);
ATF_TEST_CASE_BODY(physical_memory)
{
    const units::bytes memory = utils::physical_memory();

    if (std::strcmp(MEMORY_QUERY_TYPE, "unknown") == 0) {
        ATF_REQUIRE(memory == 0);
    } else if (std::strcmp(MEMORY_QUERY_TYPE, "sysctlbyname") == 0) {
        ATF_REQUIRE(memory > 0);
        ATF_REQUIRE(memory < 100 * units::TB); // Large enough for now...
    } else {
        fail("Unimplemented memory query type");
    }
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, physical_memory);
}
