// Copyright 2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#include "model/metadata.hpp"
#include "os/freebsd/reqs_checker_features.hpp"

extern "C" {
#include <unistd.h>
}

std::string
freebsd::reqs_checker_features::exec(const model::metadata& md,
                                     const utils::config::tree&,
                                     const std::string&,
                                     const utils::fs::path&) const
{
    std::string reason = "";
    for (const auto& os_feature : md.required_features())
        if (!::feature_present(os_feature.c_str()))
            reason += " " + os_feature;
    if (!reason.empty())
        reason = "Required OS feature(s) not present:" + reason + ".";
    return reason;
}
