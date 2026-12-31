// Copyright 2012-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include "utils/config/exceptions.hpp"
#include "utils/config/tree.ipp"
#include "utils/format/macros.hpp"

namespace config = utils::config;

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
config::error::error(const std::string& message) : std::runtime_error(message)
{
}

/// Destructor for the error.
config::error::~error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param key The key that caused the combination conflict.
/// \param format The plain-text error message.
config::bad_combination_error::bad_combination_error(
    const detail::tree_key& key, const std::string& format) :
    error(F(format.empty() ? "Combination conflict in key '%s'" : format) %
          detail::flatten_key(key))
{
}

/// Destructor for the error.
config::bad_combination_error::~bad_combination_error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
config::invalid_key_error::invalid_key_error(const std::string& message) :
    error(message)
{
}

/// Destructor for the error.
config::invalid_key_error::~invalid_key_error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param key The unknown key.
/// \param message The plain-text error message.
config::invalid_key_value::invalid_key_value(const detail::tree_key& key,
                                             const std::string& message) :
    error(F("Invalid value for property '%s': %s") % detail::flatten_key(key) %
          message)
{
}

/// Destructor for the error.
config::invalid_key_value::~invalid_key_value(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
config::syntax_error::syntax_error(const std::string& message) : error(message)
{
}

/// Destructor for the error.
config::syntax_error::~syntax_error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param key The unknown key.
/// \param format The message for the error.  Must include a single "%s"
///     placedholder, which will be replaced by the key itself.
config::unknown_key_error::unknown_key_error(const detail::tree_key& key,
                                             const std::string& format) :
    error(F(format.empty() ? "Unknown configuration property '%s'" : format) %
          detail::flatten_key(key))
{
}

/// Destructor for the error.
config::unknown_key_error::~unknown_key_error(void) throw()
{
}

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
config::value_error::value_error(const std::string& message) : error(message)
{
}

/// Destructor for the error.
config::value_error::~value_error(void) throw()
{
}
