// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <cstdlib>

#include "utils/test_utils.ipp"

ATF_TEST_CASE(config_in_head);
ATF_TEST_CASE_HEAD(config_in_head)
{
    if (has_config_var("the-variable")) {
        set_md_var("descr",
                   "the-variable is " + get_config_var("the-variable"));
    }
}
ATF_TEST_CASE_BODY(config_in_head)
{
    utils::abort_without_coredump();
}

ATF_TEST_CASE(crash_list);
ATF_TEST_CASE_HEAD(crash_list)
{
    utils::abort_without_coredump();
}
ATF_TEST_CASE_BODY(crash_list)
{
    utils::abort_without_coredump();
}

ATF_TEST_CASE_WITHOUT_HEAD(no_properties);
ATF_TEST_CASE_BODY(no_properties)
{
    utils::abort_without_coredump();
}

ATF_TEST_CASE(some_properties);
ATF_TEST_CASE_HEAD(some_properties)
{
    set_md_var("descr", "This is a description");
    set_md_var("require.progs", "non-existent /bin/ls");
}
ATF_TEST_CASE_BODY(some_properties)
{
    utils::abort_without_coredump();
}

ATF_INIT_TEST_CASES(tcs)
{
    std::string enabled;

    const char* tests = std::getenv("TESTS");
    if (tests == NULL)
        enabled = "config_in_head crash_list no_properties some_properties";
    else
        enabled = tests;

    if (enabled.find("config_in_head") != std::string::npos)
        ATF_ADD_TEST_CASE(tcs, config_in_head);
    if (enabled.find("crash_list") != std::string::npos)
        ATF_ADD_TEST_CASE(tcs, crash_list);
    if (enabled.find("no_properties") != std::string::npos)
        ATF_ADD_TEST_CASE(tcs, no_properties);
    if (enabled.find("some_properties") != std::string::npos)
        ATF_ADD_TEST_CASE(tcs, some_properties);
}
