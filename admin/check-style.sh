#!/bin/sh
# Copyright 2011-2026 The Kyua Authors.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause

# shellcheck shell=dash

# \file admin/check-style.sh
#
# Sanity checks the coding style of all source files in the project tree.

ProgName="${0##*/}"

# Prints an error message and exits.
#
# \param ... Parts of the error message; concatenated using a space as the
#     separator.
err() {
    echo "${ProgName}:" "${@}" 1>&2
    exit 1
}


# Locates all source files within the project directory.
#
# We require the project to have been configured in a directory that is separate
# from the source tree.   This is to allow us to easily filter out build
# artifacts from our search.
#
# \param srcdir Absolute path to the source directory.
# \param builddir Absolute path to the build directory.
find_sources() {
    local srcdir="${1}"; shift
    local builddir="${1}"; shift

    local builddir_args=

    if [ -n "${builddir}" ] && [ "${builddir}" != "${srcdir}" ]; then
        builddir_args="\! -path '*/${builddir##*/}/*'"
    fi

    (
        cd "${srcdir}" &&
        find . -type f -a \
                  \! -path "*/.git/*" \
                  \! -path "*/.deps/*" \
                  \! -path "*/autom4te.cache/*" \
                  \! -name "Makefile.in" \
                  \! -name "Makefile" \
                  \! -name "aclocal.m4" \
                  \! -name "config.h.in" \
                  \! -name "configure" \
                  \! -name "testsuite" \
                 "${builddir_args}"
    )
}


# Prints the style rules applicable to a given file.
#
# \param file Path to the source file.
guess_rules() {
    local file="${1}"; shift

    case "${file}" in
    *ax_*.m4|*/Makefile.in|*/Makefile.am) ;;
    *Makefile*) echo common make ;;
    *.[1-9]|*.[1-9].in) echo manpage ;;
    *.cpp|*.hpp) echo cpp ;;
    *.sh) echo common shell ;;
    *) echo common;;
    esac
}


# Validates a given file against the rules that apply to it.
#
# \param srcdir Absolute path to the source directory.
# \param file Name of the file to validate relative to srcdir.
#
# \return 0 if the file is valid; 1 otherwise, in which case the style
# violations are printed to the output.
check_file() {
    local srcdir="${1}"; shift
    local file="${1}"; shift

    local err=0
    for rule in $(guess_rules "${file}"); do
        case "${rule}" in
        manpage)
            "${srcdir}/admin/check-style-manpage.sh" \
                "${srcdir}/${file}" || err=1
            ;;
        *)
            awk -f "${srcdir}/admin/check-style-${rule}.awk" \
                "${srcdir}/${file}" || err=1
            ;;
        esac
    done

    return "${err}"
}


# Entry point.
main() {
    local builddir=.
    local srcdir=.

    local arg
    while getopts :b:s: arg; do
        case "${arg}" in
        b)
            builddir="${OPTARG}"
            ;;

        s)
            srcdir="${OPTARG}"
            ;;

        *)
            err "Unknown option -${OPTARG}"
            ;;
        esac
    done
    shift $(( OPTIND - 1 ))

    srcdir="$(cd "${srcdir}" && pwd -P)"

    local sources
    if [ ${#} -gt 0 ]; then
        sources="$*"
    else
        builddir="$(cd "${builddir}" && pwd -P)"

        [ "${srcdir}" != "${builddir}" ] || \
            err "srcdir and builddir cannot match; reconfigure the package" \
                "in a separate directory"
        sources="$(find_sources "${srcdir}" "${builddir}")"
    fi

    local ok=0
    for file in ${sources}; do
        # shellcheck disable=SC2155
        local file="$(echo "${file}" | sed -e "s,\\./,,")"

        check_file "${srcdir}" "${file}" || ok=1
    done

    return "${ok}"
}


main "${@}"
