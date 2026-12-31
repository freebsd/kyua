// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <cstdlib>
#include <iostream>

#include "utils/test_utils.ipp"

ATF_TEST_CASE_WITHOUT_HEAD(no_properties);
ATF_TEST_CASE_BODY(no_properties)
{
}

ATF_TEST_CASE(one_property);
ATF_TEST_CASE_HEAD(one_property)
{
    set_md_var("descr", "Does nothing but has one metadata property");
}
ATF_TEST_CASE_BODY(one_property)
{
    utils::abort_without_coredump();
}

ATF_TEST_CASE(many_properties);
ATF_TEST_CASE_HEAD(many_properties)
{
    set_md_var("descr", "    A description with some padding");
    set_md_var("require.arch", "some-architecture");
    set_md_var("require.config", "var1 var2 var3");
    set_md_var("require.files", "/my/file1 /some/other/file");
    set_md_var("require.machine", "some-platform");
    set_md_var("require.progs", "bin1 bin2 /nonexistent/bin3");
    set_md_var("require.user", "root");
    set_md_var("X-no-meaning", "I am a custom variable");
}
ATF_TEST_CASE_BODY(many_properties)
{
    utils::abort_without_coredump();
}

ATF_TEST_CASE_WITH_CLEANUP(with_cleanup);
ATF_TEST_CASE_HEAD(with_cleanup)
{
    set_md_var("timeout", "250");
}
ATF_TEST_CASE_BODY(with_cleanup)
{
    std::cout << "Body message to stdout\n";
    std::cerr << "Body message to stderr\n";
}
ATF_TEST_CASE_CLEANUP(with_cleanup)
{
    std::cout << "Cleanup message to stdout\n";
    std::cerr << "Cleanup message to stderr\n";
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, no_properties);
    ATF_ADD_TEST_CASE(tcs, one_property);
    ATF_ADD_TEST_CASE(tcs, many_properties);
    ATF_ADD_TEST_CASE(tcs, with_cleanup);
}
