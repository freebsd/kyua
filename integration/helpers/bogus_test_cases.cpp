// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

extern "C" {
#include <signal.h>
#include <unistd.h>
}

#include <atf-c++.hpp>
#include <cstdlib>

ATF_TEST_CASE_WITHOUT_HEAD(die);
ATF_TEST_CASE_BODY(die)
{
    ::kill(::getpid(), SIGKILL);
}

ATF_TEST_CASE_WITHOUT_HEAD(exit);
ATF_TEST_CASE_BODY(exit)
{
    std::exit(EXIT_SUCCESS);
}

ATF_TEST_CASE_WITHOUT_HEAD(pass);
ATF_TEST_CASE_BODY(pass)
{
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, die);
    ATF_ADD_TEST_CASE(tcs, exit);
    ATF_ADD_TEST_CASE(tcs, pass);
}
