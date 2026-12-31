// Copyright 2010-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>

#include "utils/cmdline/globals.hpp"

namespace cmdline = utils::cmdline;

ATF_TEST_CASE_WITHOUT_HEAD(progname__absolute);
ATF_TEST_CASE_BODY(progname__absolute)
{
    cmdline::init("/path/to/foobar");
    ATF_REQUIRE_EQ("foobar", cmdline::progname());
}

ATF_TEST_CASE_WITHOUT_HEAD(progname__relative);
ATF_TEST_CASE_BODY(progname__relative)
{
    cmdline::init("to/barbaz");
    ATF_REQUIRE_EQ("barbaz", cmdline::progname());
}

ATF_TEST_CASE_WITHOUT_HEAD(progname__plain);
ATF_TEST_CASE_BODY(progname__plain)
{
    cmdline::init("program");
    ATF_REQUIRE_EQ("program", cmdline::progname());
}

ATF_TEST_CASE_WITHOUT_HEAD(progname__override_for_testing);
ATF_TEST_CASE_BODY(progname__override_for_testing)
{
    cmdline::init("program");
    ATF_REQUIRE_EQ("program", cmdline::progname());

    cmdline::init("foo", true);
    ATF_REQUIRE_EQ("foo", cmdline::progname());
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, progname__absolute);
    ATF_ADD_TEST_CASE(tcs, progname__relative);
    ATF_ADD_TEST_CASE(tcs, progname__plain);
    ATF_ADD_TEST_CASE(tcs, progname__override_for_testing);
}
