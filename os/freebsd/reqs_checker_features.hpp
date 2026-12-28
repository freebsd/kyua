// Copyright 2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

/// \file os/freebsd/reqs_checker_features.hpp
///
/// FreeBSD OS feature requirement checker.

#if !defined(FREEBSD_REQS_CHECKER_FEATURES)
#define FREEBSD_REQS_CHECKER_FEATURES

#include "engine/requirements.hpp"
#include "model/metadata_fwd.hpp"
#include "utils/config/tree_fwd.hpp"
#include "utils/fs/path_fwd.hpp"

namespace freebsd {

class reqs_checker_features : public engine::reqs_checker {
public:
    std::string exec(const model::metadata&, const utils::config::tree&,
                     const std::string&, const utils::fs::path&) const;
};

} // namespace freebsd

#endif // !defined(FREEBSD_REQS_CHECKER_FEATURES)
