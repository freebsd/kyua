# Copyright 2011-2026 The Kyua Authors.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause


utils_test_case no_args
no_args_body() {
    cat >experr <<EOF || atf_fail "Failed to create experr"
Usage error: No command provided.
Type 'kyua help' for usage information.
EOF

    atf_check -s exit:3 -e file:experr kyua
}


utils_test_case unknown_option
unknown_option_body() {
    cat >experr <<EOF || atf_fail "Failed to create experr"
Usage error: Unknown option --this_is_unknown.
Type 'kyua help' for usage information.
EOF

    atf_check -s exit:3 -e file:experr kyua --this_is_unknown
}


utils_test_case unknown_command
unknown_command_body() {
    cat >experr <<EOF || atf_fail "Failed to create experr"
Usage error: Unknown command 'i_am_not_known'.
Type 'kyua help' for usage information.
EOF

    atf_check -s exit:3 -e file:experr kyua i_am_not_known
}


utils_test_case nonexistent_home
nonexistent_home_body() {
    atf_check mkdir tmp
    export HOME="${PWD}/missing"
    export TMPDIR="${PWD}/tmp"
    echo "syntax(2)" >Kyuafile || atf_fail "Failed to create Kyuafile"

    atf_check -o ignore kyua test
    atf_check test ! -e "${HOME}"
    atf_check test -f tmp/kyua.*.log
    atf_check test -f results.*.db
    atf_check -o ignore kyua report
}


utils_test_case logfile__default
logfile__default_body() {
    atf_check test ! -d .kyua/logs/
    atf_check -s exit:3 -e ignore kyua
    atf_check test -d .kyua/logs/
}


utils_test_case logfile__override
logfile__override_body() {
    atf_check test ! -f test.log
    atf_check -s exit:3 -e ignore kyua --logfile=test.log

    atf_check test ! -d .kyua/logs/
    atf_check test -f test.log

    atf_check grep -q ' E .* No command provided' test.log
}


utils_test_case loglevel__default
loglevel__default_body() {
    atf_check test ! -f test.log
    atf_check -s exit:3 -e ignore kyua --logfile=test.log

    atf_check test ! -d .kyua/logs/
    atf_check test -f test.log

    atf_check grep -q ' E .* No command provided' test.log
    atf_check -s exit:1 grep -q ' D ' test.log
}


utils_test_case loglevel__lower
loglevel__lower_body() {
    atf_check test ! -f test.log
    atf_check -s exit:3 -e ignore kyua --logfile=test.log \
        --loglevel=warning

    atf_check test ! -d .kyua/logs/
    atf_check test -f test.log

    atf_check grep -q ' E .* No command provided' test.log
    atf_check -s exit:1 grep -q ' I ' test.log
}


utils_test_case loglevel__higher
loglevel__higher_body() {
    atf_check test ! -f test.log
    atf_check -s exit:3 -e ignore kyua --logfile=test.log \
        --loglevel=debug

    atf_check test ! -d .kyua/logs/
    atf_check test -f test.log

    atf_check grep -q ' E .* No command provided' test.log
    atf_check grep -q ' D ' test.log
}


utils_test_case loglevel__off
loglevel__off_body() {
    atf_check -o ignore kyua --loglevel=off help
    atf_check test ! -d .kyua/logs

    atf_check -o ignore kyua --loglevel=off \
        --logfile=logs/test.log help
    atf_check test ! -d logs
}


atf_init_test_cases() {
    atf_add_test_case no_args
    atf_add_test_case unknown_option
    atf_add_test_case unknown_command

    atf_add_test_case nonexistent_home

    atf_add_test_case logfile__default
    atf_add_test_case logfile__override

    atf_add_test_case loglevel__default
    atf_add_test_case loglevel__lower
    atf_add_test_case loglevel__higher
    atf_add_test_case loglevel__off

    # Tests for the global configuration-related flags are found in the
    # cmd_config_test test program.
}
