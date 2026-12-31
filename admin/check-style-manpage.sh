#!/bin/sh
#
# Run mandoc on source files.

err() {
    local exit_code="$1"; shift
    error "$@"
    exit "${exit_code}"
}
error() {
    echo "${0##*/}: ERROR: install mandoc before running this script"
}

usage() {
    cat <<EOF
usage: ${0##*/} [-b builddir] [-s srcdir]

-b builddir     Directory where build artifacts are located.
                Setting this properly avoids false positives with missing
                cross-references.

-s srcdir       Directory where source files are located.
                Setting this properly avoids false positives with missing
                cross-references.
EOF
    exit 1
}

if ! MANDOC="$(command -v mandoc)"; then
    err 1 "This script requires mandoc"
fi

builddir=.
srcdir=.
case "$(uname)" in
FreeBSD)
    ignore_missing_manpages=false
    wlevel=base
    ;;
*)
    # mandoc dumps out lots of false positives when not run on FreeBSD.
    #
    # FWIW, mandoc can also dump out a ton of false positives when MK_TESTS=no
    # or when the package isn't installed to the base system as well on
    # FreeBSD, but detecting/handling these scenarios aren't worth the
    # complexity.
    ignore_missing_manpages=true
    wlevel=warning
    ;;
esac

while getopts b:iIs:w: optch; do
    case "${optch}" in
    b)
        builddir="${OPTARG}"
        ;;
    i)
        ignore_missing_manpages=true
        ;;
    I)
        ignore_missing_manpages=false
        ;;
    s)
        srcdir="${OPTARG}"
        ;;
    w)
        wlevel="${OPTARG}"
        ;;
    *)
        usage
        ;;
    esac
done
shift $(( OPTIND - 1 ))

export MANPATH="${builddir}/doc:${srcdir}/doc"

if ! lint_output_dir="$(mktemp -d manlint-tmp.XXXXXXXX)"; then
    err 1 "Could not create temporary directory for linting results"
fi
trap 'rm -Rf "${lint_output_dir}/"' EXIT INT TERM

exit_code=0
for file in "$@"; do
    lint_output_filtered="${lint_output_dir}/filtered"
    lint_output_raw="${lint_output_dir}/lint"

    "${MANDOC}" -Tlint ${wlevel:+-W "${wlevel}"} "${file}" > \
        "${lint_output_raw}"
    rc=$?
    if [ "${rc}" -eq 1 ] || [ "${rc}" -eq 2 ] &&
        ! ${ignore_missing_manpages}; then
        awk '! /referenced manual not found: Xr /' \
            "${lint_output_raw}" > \
            "${lint_output_filtered}"
        lint_output="${lint_output_filtered}"
    else
        lint_output="${lint_output_raw}"
    fi
    printf "%s: %s - " "${0##*/}" "${file}"
    if [ -s "${lint_output}" ]; then
        echo "NOT OK"
        exit_code=1
    else
        echo "OK"
    fi
done

exit "${exit_code}"

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
