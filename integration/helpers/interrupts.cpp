// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

extern "C" {
#include <unistd.h>
}

#include <atf-c++.hpp>
#include <fstream>

ATF_TEST_CASE_WITH_CLEANUP(block_body);
ATF_TEST_CASE_HEAD(block_body)
{
    set_md_var("require.config", "body-cookie cleanup-cookie");
}
ATF_TEST_CASE_BODY(block_body)
{
    const std::string cookie(get_config_var("body-cookie"));
    std::ofstream output(cookie.c_str());
    output.close();
    for (;;)
        ::pause();
}
ATF_TEST_CASE_CLEANUP(block_body)
{
    const std::string cookie(get_config_var("cleanup-cookie"));
    std::ofstream output(cookie.c_str());
    output.close();
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, block_body);
}
