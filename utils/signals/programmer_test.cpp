// Copyright 2010-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include "utils/signals/programmer.hpp"

extern "C" {
#include <signal.h>
#include <unistd.h>
}

#include <atf-c++.hpp>

#include "utils/sanity.hpp"

namespace signals = utils::signals;

namespace {

namespace sigchld {

static bool happened_1;
static bool happened_2;

void
handler_1(const int signo)
{
    PRE(signo == SIGCHLD);
    happened_1 = true;
}

void
handler_2(const int signo)
{
    PRE(signo == SIGCHLD);
    happened_2 = true;
}

} // namespace sigchld

} // anonymous namespace

ATF_TEST_CASE_WITHOUT_HEAD(program_unprogram);
ATF_TEST_CASE_BODY(program_unprogram)
{
    signals::programmer programmer(SIGCHLD, sigchld::handler_1);
    sigchld::happened_1 = false;
    ::kill(::getpid(), SIGCHLD);
    ATF_REQUIRE(sigchld::happened_1);

    programmer.unprogram();
    sigchld::happened_1 = false;
    ::kill(::getpid(), SIGCHLD);
    ATF_REQUIRE(!sigchld::happened_1);
}

ATF_TEST_CASE_WITHOUT_HEAD(scope);
ATF_TEST_CASE_BODY(scope)
{
    {
        signals::programmer programmer(SIGCHLD, sigchld::handler_1);
        sigchld::happened_1 = false;
        ::kill(::getpid(), SIGCHLD);
        ATF_REQUIRE(sigchld::happened_1);
    }

    sigchld::happened_1 = false;
    ::kill(::getpid(), SIGCHLD);
    ATF_REQUIRE(!sigchld::happened_1);
}

ATF_TEST_CASE_WITHOUT_HEAD(nested);
ATF_TEST_CASE_BODY(nested)
{
    signals::programmer programmer_1(SIGCHLD, sigchld::handler_1);
    sigchld::happened_1 = false;
    sigchld::happened_2 = false;
    ::kill(::getpid(), SIGCHLD);
    ATF_REQUIRE(sigchld::happened_1);
    ATF_REQUIRE(!sigchld::happened_2);

    signals::programmer programmer_2(SIGCHLD, sigchld::handler_2);
    sigchld::happened_1 = false;
    sigchld::happened_2 = false;
    ::kill(::getpid(), SIGCHLD);
    ATF_REQUIRE(!sigchld::happened_1);
    ATF_REQUIRE(sigchld::happened_2);

    programmer_2.unprogram();
    sigchld::happened_1 = false;
    sigchld::happened_2 = false;
    ::kill(::getpid(), SIGCHLD);
    ATF_REQUIRE(sigchld::happened_1);
    ATF_REQUIRE(!sigchld::happened_2);

    programmer_1.unprogram();
    sigchld::happened_1 = false;
    sigchld::happened_2 = false;
    ::kill(::getpid(), SIGCHLD);
    ATF_REQUIRE(!sigchld::happened_1);
    ATF_REQUIRE(!sigchld::happened_2);
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, program_unprogram);
    ATF_ADD_TEST_CASE(tcs, scope);
    ATF_ADD_TEST_CASE(tcs, nested);
}
