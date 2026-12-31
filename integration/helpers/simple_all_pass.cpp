// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <iostream>

ATF_TEST_CASE_WITHOUT_HEAD(pass);
ATF_TEST_CASE_BODY(pass)
{
    std::cout << "This is the stdout of pass\n";
    std::cerr << "This is the stderr of pass\n";
}

ATF_TEST_CASE_WITHOUT_HEAD(skip);
ATF_TEST_CASE_BODY(skip)
{
    std::cout << "This is the stdout of skip\n";
    std::cerr << "This is the stderr of skip\n";
    skip("The reason for skipping is this");
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, pass);
    ATF_ADD_TEST_CASE(tcs, skip);
}
