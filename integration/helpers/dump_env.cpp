// Copyright 2015-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

// \file integration/helpers/dump_env.cpp
// \brief Dumps all environment variables.
//
// This helper program allows comparing the printed environment variables
// to what 'kyua report --verbose' may output.  It does so by sorting the
// variables and allowing the caller to customize how the output looks
// like (indentation for each line and for continuation lines).

#include <cstdlib>
#include <iostream>

#include "utils/env.hpp"
#include "utils/text/operations.ipp"

namespace text = utils::text;

int
main(const int argc, const char* const* const argv)
{
    if (argc != 3) {
        std::cerr << "Usage: dump_env <prefix> <continuation-prefix>\n";
        return EXIT_FAILURE;
    }
    const char* prefix = argv[1];
    const char* continuation_prefix = argv[2];

    const std::map<std::string, std::string> env = utils::getallenv();
    for (std::map<std::string, std::string>::const_iterator iter = env.begin();
         iter != env.end(); ++iter) {
        const std::string& name = (*iter).first;
        const std::vector<std::string> value = text::split((*iter).second,
                                                           '\n');

        if (value.empty()) {
            std::cout << prefix << name << "=\n";
        } else {
            std::cout << prefix << name << '=' << value[0] << '\n';
            for (std::vector<std::string>::size_type i = 1; i < value.size();
                 ++i) {
                std::cout << continuation_prefix << value[i] << '\n';
            }
        }
    }

    return EXIT_SUCCESS;
}
