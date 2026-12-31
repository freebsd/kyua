// Copyright 2012-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include "utils/text/exceptions.hpp"

namespace text = utils::text;

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
text::error::error(const std::string& message) : std::runtime_error(message)
{
}

/// Destructor for the error.
text::error::~error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
text::regex_error::regex_error(const std::string& message) : error(message)
{
}

/// Destructor for the error.
text::regex_error::~regex_error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
text::syntax_error::syntax_error(const std::string& message) : error(message)
{
}

/// Destructor for the error.
text::syntax_error::~syntax_error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
text::value_error::value_error(const std::string& message) : error(message)
{
}

/// Destructor for the error.
text::value_error::~value_error(void) throw()
{
}
