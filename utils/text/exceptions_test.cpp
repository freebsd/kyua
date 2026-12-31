// Copyright 2012-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <cstring>

#include "utils/text/exceptions.hpp"

namespace text = utils::text;

ATF_TEST_CASE_WITHOUT_HEAD(error);
ATF_TEST_CASE_BODY(error)
{
    const text::error e("Some text");
    ATF_REQUIRE(std::strcmp("Some text", e.what()) == 0);
}

ATF_TEST_CASE_WITHOUT_HEAD(regex_error);
ATF_TEST_CASE_BODY(regex_error)
{
    const text::regex_error e("Some text");
    ATF_REQUIRE(std::strcmp("Some text", e.what()) == 0);
}

ATF_TEST_CASE_WITHOUT_HEAD(syntax_error);
ATF_TEST_CASE_BODY(syntax_error)
{
    const text::syntax_error e("Some text");
    ATF_REQUIRE(std::strcmp("Some text", e.what()) == 0);
}

ATF_TEST_CASE_WITHOUT_HEAD(value_error);
ATF_TEST_CASE_BODY(value_error)
{
    const text::value_error e("Some text");
    ATF_REQUIRE(std::strcmp("Some text", e.what()) == 0);
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, error);
    ATF_ADD_TEST_CASE(tcs, regex_error);
    ATF_ADD_TEST_CASE(tcs, syntax_error);
    ATF_ADD_TEST_CASE(tcs, value_error);
}
