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
    expect_death("Won't die");
}

ATF_TEST_CASE_WITHOUT_HEAD(exit);
ATF_TEST_CASE_BODY(exit)
{
    expect_exit(12, "Invalid exit code");
    std::exit(34);
}

ATF_TEST_CASE_WITHOUT_HEAD(failure);
ATF_TEST_CASE_BODY(failure)
{
    expect_fail("Does not fail");
}

ATF_TEST_CASE_WITHOUT_HEAD(pass);
ATF_TEST_CASE_BODY(pass)
{
}

ATF_TEST_CASE_WITHOUT_HEAD(signal);
ATF_TEST_CASE_BODY(signal)
{
    expect_signal(SIGTERM, "Invalid signal");
    ::kill(::getpid(), SIGKILL);
}

ATF_TEST_CASE(timeout);
ATF_TEST_CASE_HEAD(timeout)
{
    set_md_var("timeout", "15");
}
ATF_TEST_CASE_BODY(timeout)
{
    expect_timeout("Does not time out");
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, die);
    ATF_ADD_TEST_CASE(tcs, exit);
    ATF_ADD_TEST_CASE(tcs, failure);
    ATF_ADD_TEST_CASE(tcs, pass);
    ATF_ADD_TEST_CASE(tcs, signal);
    ATF_ADD_TEST_CASE(tcs, timeout);
}
