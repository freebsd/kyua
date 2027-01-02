# Copyright 2011-2026 The Kyua Authors.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause


# Creates a new database file in the store directory.
#
# Subsequent invocations of db-exec should just pick this new file up.
create_empty_store() {
    cat >Kyuafile <<EOF || atf_fail "Failed to create Kyuafile"
syntax(2)
EOF
    atf_check -o ignore kyua test
}


utils_test_case one_arg
one_arg_body() {
    create_empty_store

    atf_check -o save:metadata.csv kyua db-exec "SELECT * FROM metadata"
    atf_check grep -q 'schema_version,.*timestamp' metadata.csv
}


utils_test_case many_args
many_args_body() {
    create_empty_store

    atf_check -o save:metadata.csv kyua db-exec SELECT "*" FROM metadata
    atf_check grep -q 'schema_version,.*timestamp' metadata.csv
}


utils_test_case no_args
no_args_body() {
    atf_check -s exit:3 -e match:"Not enough arguments" kyua db-exec
    atf_check test ! -d .kyua/store/
}


utils_test_case invalid_statement
invalid_statement_body() {
    create_empty_store

    atf_check -s exit:1 -e match:"SQLite error.*foo" kyua db-exec foo
}


utils_test_case no_create_store
no_create_store_body() {
    atf_check -s exit:1 -e match:"No previous results.*not-here" \
        kyua db-exec --results-file=not-here "SELECT * FROM metadata"
    atf_check test ! -f not-here
}


utils_test_case results_file__default_home
results_file__default_home_body() {
    HOME=home-dir
    atf_check mkdir "${HOME}"
    create_empty_store

    atf_check -o save:metadata.csv kyua db-exec "SELECT * FROM metadata"
    atf_check test -f home-dir/.kyua/store/*.db
    atf_check grep -q 'schema_version,.*timestamp' metadata.csv
}


utils_test_case results_file__explicit__ok
results_file__explicit__ok_body() {
    create_empty_store
    atf_check mv .kyua/store/*.db custom.db
    atf_check rmdir .kyua/store

    HOME=home-dir
    atf_check -o save:metadata.csv \
        kyua --logfile=/dev/null db-exec -r custom.db "SELECT * FROM metadata"
    atf_check test ! -d home-dir/.kyua
    atf_check grep -q 'schema_version,.*timestamp' metadata.csv
}


utils_test_case results_file__explicit__fail
results_file__explicit__fail_head() {
    atf_set "require.user" "unprivileged"
}
results_file__explicit__fail_body() {
    atf_check -s exit:1 -e match:"No previous results.*foo.db" \
        kyua db-exec --results-file=foo.db "SELECT * FROM metadata"
}


utils_test_case no_headers_flag
no_headers_flag_body() {
    create_empty_store

    atf_check kyua db-exec "CREATE TABLE data" \
        "(a INTEGER PRIMARY KEY, b INTEGER, c TEXT)"
    atf_check kyua db-exec "INSERT INTO data VALUES (65, 43, NULL)"
    atf_check kyua db-exec "INSERT INTO data VALUES (23, 42, 'foo')"

    cat >expout <<EOF || atf_fail "Failed to create expout"
a,b,c
23,42,foo
65,43,NULL
EOF
    atf_check -o file:expout kyua db-exec "SELECT * FROM data ORDER BY a"

    atf_check -o save:expout2 tail -n 2 expout
    atf_check -o file:expout2 \
        kyua db-exec --no-headers "SELECT * FROM data ORDER BY a"
}


atf_init_test_cases() {
    atf_add_test_case one_arg
    atf_add_test_case many_args
    atf_add_test_case no_args
    atf_add_test_case invalid_statement
    atf_add_test_case no_create_store

    atf_add_test_case results_file__default_home
    atf_add_test_case results_file__explicit__ok
    atf_add_test_case results_file__explicit__fail

    atf_add_test_case no_headers_flag
}
