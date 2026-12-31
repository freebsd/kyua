// Copyright 2011-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>

int
main(void)
{
    std::cerr << "This is not a valid test program!\n";

    const char* cookie = std::getenv("CREATE_COOKIE");
    if (cookie != NULL && std::strlen(cookie) > 0) {
        std::ofstream file(cookie);
        if (!file)
            std::abort();
        file << "Cookie file\n";
        file.close();
    }

    return EXIT_SUCCESS;
}
