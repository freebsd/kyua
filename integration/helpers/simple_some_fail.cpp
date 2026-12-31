// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <iostream>

ATF_TEST_CASE_WITHOUT_HEAD(fail);
ATF_TEST_CASE_BODY(fail)
{
    std::cout << "This is the stdout of fail\n";
    std::cerr << "This is the stderr of fail\n";
    fail("This fails on purpose");
}

ATF_TEST_CASE_WITHOUT_HEAD(pass);
ATF_TEST_CASE_BODY(pass)
{
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, fail);
    ATF_ADD_TEST_CASE(tcs, pass);
}
