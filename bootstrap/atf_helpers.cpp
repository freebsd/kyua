// Copyright 2010-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <cstdlib>
#include <string>

ATF_TEST_CASE_WITHOUT_HEAD(fails);
ATF_TEST_CASE_BODY(fails)
{
    fail("Failed on purpose");
}

ATF_TEST_CASE_WITHOUT_HEAD(passes);
ATF_TEST_CASE_BODY(passes)
{
}

ATF_TEST_CASE_WITHOUT_HEAD(skips);
ATF_TEST_CASE_BODY(skips)
{
    skip("Skipped on purpose");
}

ATF_INIT_TEST_CASES(tcs)
{
    std::string enabled;

    const char* tests = std::getenv("TESTS");
    if (tests == NULL)
        enabled = "fails passes skips";
    else
        enabled = tests;

    if (enabled.find("fails") != std::string::npos)
        ATF_ADD_TEST_CASE(tcs, fails);
    if (enabled.find("passes") != std::string::npos)
        ATF_ADD_TEST_CASE(tcs, passes);
    if (enabled.find("skips") != std::string::npos)
        ATF_ADD_TEST_CASE(tcs, skips);
}
