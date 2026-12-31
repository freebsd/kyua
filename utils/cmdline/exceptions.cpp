// Copyright 2010-2026 The Kyua Authors.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-3-Clause

#include "utils/cmdline/exceptions.hpp"
#include "utils/format/macros.hpp"
#include "utils/sanity.hpp"

namespace cmdline = utils::cmdline;

#define VALIDATE_OPTION_NAME(option)                                         \
    PRE_MSG(                                                                 \
        (option.length() == 2 && (option[0] == '-' && option[1] != '-')) ||  \
            (option.length() > 2 && (option[0] == '-' && option[1] == '-')), \
        F("The option name %s must be fully specified") % option);

/// Constructs a new error with a plain-text message.
///
/// \param message The plain-text error message.
cmdline::error::error(const std::string& message) : std::runtime_error(message)
{
}

/// Destructor for the error.
cmdline::error::~error(void) throw()
{
}

/// Constructs a new usage_error.
///
/// \param message The reason behind the usage error.
cmdline::usage_error::usage_error(const std::string& message) : error(message)
{
}

/// Destructor for the error.
cmdline::usage_error::~usage_error(void) throw()
{
}

/// Constructs a new missing_option_argument_error.
///
/// \param option_ The option for which no argument was provided.  The option
///     name must be fully specified (with - or -- in front).
cmdline::missing_option_argument_error::missing_option_argument_error(
    const std::string& option_) :
    usage_error(F("Missing required argument for option %s") % option_),
    _option(option_)
{
    VALIDATE_OPTION_NAME(option_);
}

/// Destructor for the error.
cmdline::missing_option_argument_error::~missing_option_argument_error(
    void) throw()
{
}

/// Returns the option name for which no argument was provided.
///
/// \return The option name.
const std::string&
cmdline::missing_option_argument_error::option(void) const
{
    return _option;
}

/// Constructs a new option_argument_value_error.
///
/// \param option_ The option to which an invalid argument was passed.  The
///     option name must be fully specified (with - or -- in front).
/// \param argument_ The invalid argument.
/// \param reason_ The reason describing why the argument is invalid.
cmdline::option_argument_value_error::option_argument_value_error(
    const std::string& option_, const std::string& argument_,
    const std::string& reason_) :
    usage_error(F("Invalid argument '%s' for option %s: %s") % argument_ %
                option_ % reason_),
    _option(option_),
    _argument(argument_),
    _reason(reason_)
{
    VALIDATE_OPTION_NAME(option_);
}

/// Destructor for the error.
cmdline::option_argument_value_error::~option_argument_value_error(void) throw()
{
}

/// Returns the option to which the invalid argument was passed.
///
/// \return The option name.
const std::string&
cmdline::option_argument_value_error::option(void) const
{
    return _option;
}

/// Returns the invalid argument value.
///
/// \return The invalid argument.
const std::string&
cmdline::option_argument_value_error::argument(void) const
{
    return _argument;
}

/// Constructs a new unknown_option_error.
///
/// \param option_ The unknown option. The option name must be fully specified
///     (with - or -- in front).
cmdline::unknown_option_error::unknown_option_error(
    const std::string& option_) :
    usage_error(F("Unknown option %s") % option_),
    _option(option_)
{
    VALIDATE_OPTION_NAME(option_);
}

/// Destructor for the error.
cmdline::unknown_option_error::~unknown_option_error(void) throw()
{
}

/// Returns the unknown option name.
///
/// \return The unknown option.
const std::string&
cmdline::unknown_option_error::option(void) const
{
    return _option;
}
