// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <cstdlib>
#include <sstream>

#include "utils/fs/path.hpp"
#include "utils/stream.hpp"

namespace fs = utils::fs;

ATF_TEST_CASE_WITHOUT_HEAD(open_ostream__stdout);
ATF_TEST_CASE_BODY(open_ostream__stdout)
{
    const pid_t pid = atf::utils::fork();
    if (pid == 0) {
        auto output = utils::open_ostream(fs::path("/dev/stdout"));
        (*output) << "Message to stdout\n";
        output.reset();
        std::exit(EXIT_SUCCESS);
    }
    atf::utils::wait(pid, EXIT_SUCCESS, "Message to stdout\n", "");
}

ATF_TEST_CASE_WITHOUT_HEAD(open_ostream__stderr);
ATF_TEST_CASE_BODY(open_ostream__stderr)
{
    const pid_t pid = atf::utils::fork();
    if (pid == 0) {
        auto output = utils::open_ostream(fs::path("/dev/stderr"));
        (*output) << "Message to stderr\n";
        output.reset();
        std::exit(EXIT_SUCCESS);
    }
    atf::utils::wait(pid, EXIT_SUCCESS, "", "Message to stderr\n");
}

ATF_TEST_CASE_WITHOUT_HEAD(open_ostream__other);
ATF_TEST_CASE_BODY(open_ostream__other)
{
    const pid_t pid = atf::utils::fork();
    if (pid == 0) {
        auto output = utils::open_ostream(fs::path("some-file.txt"));
        (*output) << "Message to other file\n";
        output.reset();
        std::exit(EXIT_SUCCESS);
    }
    atf::utils::wait(pid, EXIT_SUCCESS, "", "");
    atf::utils::compare_file("some-file.txt", "Message to other file\n");
}

ATF_TEST_CASE_WITHOUT_HEAD(stream_length__empty);
ATF_TEST_CASE_BODY(stream_length__empty)
{
    std::istringstream input("");
    ATF_REQUIRE_EQ(0, utils::stream_length(input));
}

ATF_TEST_CASE_WITHOUT_HEAD(stream_length__some);
ATF_TEST_CASE_BODY(stream_length__some)
{
    const std::string contents(8192, 'x');
    std::istringstream input(contents);
    ATF_REQUIRE_EQ(
        contents.length(),
        static_cast<std::string::size_type>(utils::stream_length(input)));
}

ATF_TEST_CASE_WITHOUT_HEAD(read_file__ok);
ATF_TEST_CASE_BODY(read_file__ok)
{
    const char* contents = "These are\nsome file contents";
    atf::utils::create_file("input.txt", contents);
    ATF_REQUIRE_EQ(contents, utils::read_file(fs::path("input.txt")));
}

ATF_TEST_CASE_WITHOUT_HEAD(read_file__missing_file);
ATF_TEST_CASE_BODY(read_file__missing_file)
{
    ATF_REQUIRE_THROW_RE(std::runtime_error,
                         "Failed to open 'foo.txt' for read",
                         utils::read_file(fs::path("foo.txt")));
}

ATF_TEST_CASE_WITHOUT_HEAD(read_stream__empty);
ATF_TEST_CASE_BODY(read_stream__empty)
{
    std::istringstream input("");
    ATF_REQUIRE_EQ("", utils::read_stream(input));
}

ATF_TEST_CASE_WITHOUT_HEAD(read_stream__some);
ATF_TEST_CASE_BODY(read_stream__some)
{
    std::string contents;
    for (int i = 0; i < 1000; i++)
        contents += "abcdef";
    std::istringstream input(contents);
    ATF_REQUIRE_EQ(contents, utils::read_stream(input));
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, open_ostream__stdout);
    ATF_ADD_TEST_CASE(tcs, open_ostream__stderr);
    ATF_ADD_TEST_CASE(tcs, open_ostream__other);

    ATF_ADD_TEST_CASE(tcs, stream_length__empty);
    ATF_ADD_TEST_CASE(tcs, stream_length__some);

    ATF_ADD_TEST_CASE(tcs, read_file__ok);
    ATF_ADD_TEST_CASE(tcs, read_file__missing_file);

    ATF_ADD_TEST_CASE(tcs, read_stream__empty);
    ATF_ADD_TEST_CASE(tcs, read_stream__some);
}
