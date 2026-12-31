// Copyright 2010-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <cerrno>
#include <cstring>

#include "utils/format/macros.hpp"
#include "utils/fs/exceptions.hpp"

namespace fs = utils::fs;

ATF_TEST_CASE_WITHOUT_HEAD(error);
ATF_TEST_CASE_BODY(error)
{
    const fs::error e("Some text");
    ATF_REQUIRE(std::strcmp("Some text", e.what()) == 0);
}

ATF_TEST_CASE_WITHOUT_HEAD(invalid_path_error);
ATF_TEST_CASE_BODY(invalid_path_error)
{
    const fs::invalid_path_error e("some/invalid/path", "The reason");
    ATF_REQUIRE(std::strcmp("Invalid path 'some/invalid/path': The reason",
                            e.what()) == 0);
    ATF_REQUIRE_EQ("some/invalid/path", e.invalid_path());
}

ATF_TEST_CASE_WITHOUT_HEAD(join_error);
ATF_TEST_CASE_BODY(join_error)
{
    const fs::join_error e("dir1/file1", "/dir2/file2", "The reason");
    ATF_REQUIRE(std::strcmp("Cannot join paths 'dir1/file1' and '/dir2/file2': "
                            "The reason",
                            e.what()) == 0);
    ATF_REQUIRE_EQ("dir1/file1", e.textual_path1());
    ATF_REQUIRE_EQ("/dir2/file2", e.textual_path2());
}

ATF_TEST_CASE_WITHOUT_HEAD(system_error);
ATF_TEST_CASE_BODY(system_error)
{
    const fs::system_error e("Call failed", ENOENT);
    const std::string expected = F("Call failed: %s") % std::strerror(ENOENT);
    ATF_REQUIRE_EQ(expected, e.what());
    ATF_REQUIRE_EQ(ENOENT, e.original_errno());
}

ATF_TEST_CASE_WITHOUT_HEAD(unsupported_operation_error);
ATF_TEST_CASE_BODY(unsupported_operation_error)
{
    const fs::unsupported_operation_error e("Some text");
    ATF_REQUIRE(std::strcmp("Some text", e.what()) == 0);
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, error);
    ATF_ADD_TEST_CASE(tcs, invalid_path_error);
    ATF_ADD_TEST_CASE(tcs, join_error);
    ATF_ADD_TEST_CASE(tcs, system_error);
    ATF_ADD_TEST_CASE(tcs, unsupported_operation_error);
}
