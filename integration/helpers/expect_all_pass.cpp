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

#include "utils/test_utils.ipp"

ATF_TEST_CASE_WITHOUT_HEAD(die);
ATF_TEST_CASE_BODY(die)
{
    expect_death("This is the reason for death");
    utils::abort_without_coredump();
}

ATF_TEST_CASE_WITHOUT_HEAD(exit);
ATF_TEST_CASE_BODY(exit)
{
    expect_exit(12, "Exiting with correct code");
    std::exit(12);
}

ATF_TEST_CASE_WITHOUT_HEAD(failure);
ATF_TEST_CASE_BODY(failure)
{
    expect_fail("Oh no");
    fail("Forced failure");
}

ATF_TEST_CASE_WITHOUT_HEAD(signal);
ATF_TEST_CASE_BODY(signal)
{
    expect_signal(SIGTERM, "Exiting with correct signal");
    ::kill(::getpid(), SIGTERM);
}

ATF_TEST_CASE(timeout);
ATF_TEST_CASE_HEAD(timeout)
{
    set_md_var("timeout", "1");
}
ATF_TEST_CASE_BODY(timeout)
{
    expect_timeout("This times out");
    ::sleep(10);
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, die);
    ATF_ADD_TEST_CASE(tcs, exit);
    ATF_ADD_TEST_CASE(tcs, failure);
    ATF_ADD_TEST_CASE(tcs, signal);
    ATF_ADD_TEST_CASE(tcs, timeout);
}
