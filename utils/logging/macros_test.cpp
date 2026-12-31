// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <fstream>
#include <string>

#include "utils/datetime.hpp"
#include "utils/fs/path.hpp"
#include "utils/logging/macros.hpp"
#include "utils/logging/operations.hpp"

namespace datetime = utils::datetime;
namespace fs = utils::fs;
namespace logging = utils::logging;

ATF_TEST_CASE_WITHOUT_HEAD(ld);
ATF_TEST_CASE_BODY(ld)
{
    logging::set_persistency("debug", fs::path("test.log"));
    datetime::set_mock_now(2011, 2, 21, 18, 30, 0, 0);
    LD("Debug message");

    std::ifstream input("test.log");
    ATF_REQUIRE(input);

    std::string line;
    ATF_REQUIRE(std::getline(input, line).good());
    ATF_REQUIRE_MATCH("20110221-183000 D .*: Debug message", line);
}

ATF_TEST_CASE_WITHOUT_HEAD(le);
ATF_TEST_CASE_BODY(le)
{
    logging::set_persistency("debug", fs::path("test.log"));
    datetime::set_mock_now(2011, 2, 21, 18, 30, 0, 0);
    LE("Error message");

    std::ifstream input("test.log");
    ATF_REQUIRE(input);

    std::string line;
    ATF_REQUIRE(std::getline(input, line).good());
    ATF_REQUIRE_MATCH("20110221-183000 E .*: Error message", line);
}

ATF_TEST_CASE_WITHOUT_HEAD(li);
ATF_TEST_CASE_BODY(li)
{
    logging::set_persistency("debug", fs::path("test.log"));
    datetime::set_mock_now(2011, 2, 21, 18, 30, 0, 0);
    LI("Info message");

    std::ifstream input("test.log");
    ATF_REQUIRE(input);

    std::string line;
    ATF_REQUIRE(std::getline(input, line).good());
    ATF_REQUIRE_MATCH("20110221-183000 I .*: Info message", line);
}

ATF_TEST_CASE_WITHOUT_HEAD(lw);
ATF_TEST_CASE_BODY(lw)
{
    logging::set_persistency("debug", fs::path("test.log"));
    datetime::set_mock_now(2011, 2, 21, 18, 30, 0, 0);
    LW("Warning message");

    std::ifstream input("test.log");
    ATF_REQUIRE(input);

    std::string line;
    ATF_REQUIRE(std::getline(input, line).good());
    ATF_REQUIRE_MATCH("20110221-183000 W .*: Warning message", line);
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, ld);
    ATF_ADD_TEST_CASE(tcs, le);
    ATF_ADD_TEST_CASE(tcs, li);
    ATF_ADD_TEST_CASE(tcs, lw);
}
