// Copyright 2012-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <atf-c++.hpp>
#include <sstream>
#include <stdexcept>

#include "utils/units.hpp"

namespace units = utils::units;

ATF_TEST_CASE_WITHOUT_HEAD(bytes__format__tb);
ATF_TEST_CASE_BODY(bytes__format__tb)
{
    using units::GB;
    using units::TB;

    ATF_REQUIRE_EQ("2.00T", units::bytes(2 * TB).format());
    ATF_REQUIRE_EQ("45.12T", units::bytes(45 * TB + 120 * GB).format());
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__format__gb);
ATF_TEST_CASE_BODY(bytes__format__gb)
{
    using units::GB;
    using units::MB;

    ATF_REQUIRE_EQ("5.00G", units::bytes(5 * GB).format());
    ATF_REQUIRE_EQ("745.96G", units::bytes(745 * GB + 980 * MB).format());
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__format__mb);
ATF_TEST_CASE_BODY(bytes__format__mb)
{
    using units::KB;
    using units::MB;

    ATF_REQUIRE_EQ("1.00M", units::bytes(1 * MB).format());
    ATF_REQUIRE_EQ("1023.50M", units::bytes(1023 * MB + 512 * KB).format());
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__format__kb);
ATF_TEST_CASE_BODY(bytes__format__kb)
{
    using units::KB;

    ATF_REQUIRE_EQ("3.00K", units::bytes(3 * KB).format());
    ATF_REQUIRE_EQ("1.33K", units::bytes(1 * KB + 340).format());
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__format__b);
ATF_TEST_CASE_BODY(bytes__format__b)
{
    ATF_REQUIRE_EQ("0", units::bytes().format());
    ATF_REQUIRE_EQ("0", units::bytes(0).format());
    ATF_REQUIRE_EQ("1023", units::bytes(1023).format());
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__parse__tb);
ATF_TEST_CASE_BODY(bytes__parse__tb)
{
    using units::GB;
    using units::TB;

    ATF_REQUIRE_EQ(0, units::bytes::parse("0T"));
    ATF_REQUIRE_EQ(units::bytes(TB), units::bytes::parse("1T"));
    ATF_REQUIRE_EQ(units::bytes(TB), units::bytes::parse("1t"));
    ATF_REQUIRE_EQ(13567973486755LL, units::bytes::parse("12.340000T"));
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__parse__gb);
ATF_TEST_CASE_BODY(bytes__parse__gb)
{
    using units::GB;
    using units::MB;

    ATF_REQUIRE_EQ(0, units::bytes::parse("0G"));
    ATF_REQUIRE_EQ(units::bytes(GB), units::bytes::parse("1G"));
    ATF_REQUIRE_EQ(units::bytes(GB), units::bytes::parse("1g"));
    ATF_REQUIRE_EQ(13249974108LL, units::bytes::parse("12.340G"));
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__parse__mb);
ATF_TEST_CASE_BODY(bytes__parse__mb)
{
    using units::KB;
    using units::MB;

    ATF_REQUIRE_EQ(0, units::bytes::parse("0M"));
    ATF_REQUIRE_EQ(units::bytes(MB), units::bytes::parse("1M"));
    ATF_REQUIRE_EQ(units::bytes(MB), units::bytes::parse("1m"));
    ATF_REQUIRE_EQ(12939427, units::bytes::parse("12.34000M"));
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__parse__kb);
ATF_TEST_CASE_BODY(bytes__parse__kb)
{
    using units::KB;

    ATF_REQUIRE_EQ(0, units::bytes::parse("0K"));
    ATF_REQUIRE_EQ(units::bytes(KB), units::bytes::parse("1K"));
    ATF_REQUIRE_EQ(units::bytes(KB), units::bytes::parse("1k"));
    ATF_REQUIRE_EQ(12636, units::bytes::parse("12.34K"));
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__parse__b);
ATF_TEST_CASE_BODY(bytes__parse__b)
{
    ATF_REQUIRE_EQ(0, units::bytes::parse("0"));
    ATF_REQUIRE_EQ(89, units::bytes::parse("89"));
    ATF_REQUIRE_EQ(1234, units::bytes::parse("1234"));
    ATF_REQUIRE_EQ(1234567890, units::bytes::parse("1234567890"));
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__parse__error);
ATF_TEST_CASE_BODY(bytes__parse__error)
{
    ATF_REQUIRE_THROW_RE(std::runtime_error, "empty", units::bytes::parse(""));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "empty", units::bytes::parse("k"));

    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'.'",
                         units::bytes::parse("."));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'3.'",
                         units::bytes::parse("3."));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'.3'",
                         units::bytes::parse(".3"));

    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*' t'",
                         units::bytes::parse(" t"));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'.t'",
                         units::bytes::parse(".t"));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'12 t'",
                         units::bytes::parse("12 t"));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'12.t'",
                         units::bytes::parse("12.t"));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'.12t'",
                         units::bytes::parse(".12t"));
    ATF_REQUIRE_THROW_RE(std::runtime_error, "Invalid.*'abt'",
                         units::bytes::parse("abt"));
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__istream__one_word);
ATF_TEST_CASE_BODY(bytes__istream__one_word)
{
    std::istringstream input("12M");

    units::bytes bytes;
    input >> bytes;
    ATF_REQUIRE(input.eof());
    ATF_REQUIRE_EQ(units::bytes(12 * units::MB), bytes);
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__istream__many_words);
ATF_TEST_CASE_BODY(bytes__istream__many_words)
{
    std::istringstream input("12M more");

    units::bytes bytes;
    input >> bytes;
    ATF_REQUIRE(input.good());
    ATF_REQUIRE_EQ(units::bytes(12 * units::MB), bytes);

    std::string word;
    input >> word;
    ATF_REQUIRE_EQ("more", word);
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__istream__error);
ATF_TEST_CASE_BODY(bytes__istream__error)
{
    std::istringstream input("12.M more");

    units::bytes bytes(123456789);
    input >> bytes;
    ATF_REQUIRE(input.bad());
    ATF_REQUIRE_EQ(units::bytes(123456789), bytes);
}

ATF_TEST_CASE_WITHOUT_HEAD(bytes__ostream);
ATF_TEST_CASE_BODY(bytes__ostream)
{
    std::ostringstream output;
    output << "foo " << units::bytes(5 * units::KB) << " bar";
    ATF_REQUIRE_EQ("foo 5.00K bar", output.str());
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, bytes__format__tb);
    ATF_ADD_TEST_CASE(tcs, bytes__format__gb);
    ATF_ADD_TEST_CASE(tcs, bytes__format__mb);
    ATF_ADD_TEST_CASE(tcs, bytes__format__kb);
    ATF_ADD_TEST_CASE(tcs, bytes__format__b);

    ATF_ADD_TEST_CASE(tcs, bytes__parse__tb);
    ATF_ADD_TEST_CASE(tcs, bytes__parse__gb);
    ATF_ADD_TEST_CASE(tcs, bytes__parse__mb);
    ATF_ADD_TEST_CASE(tcs, bytes__parse__kb);
    ATF_ADD_TEST_CASE(tcs, bytes__parse__b);
    ATF_ADD_TEST_CASE(tcs, bytes__parse__error);

    ATF_ADD_TEST_CASE(tcs, bytes__istream__one_word);
    ATF_ADD_TEST_CASE(tcs, bytes__istream__many_words);
    ATF_ADD_TEST_CASE(tcs, bytes__istream__error);
    ATF_ADD_TEST_CASE(tcs, bytes__ostream);
}
