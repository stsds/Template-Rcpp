#!/bin/sh
# Configure the optional standalone C++ build from any working directory.
set -eu
source_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_tests=OFF
while getopts "th" opt; do
    case "$opt" in
        t) build_tests=ON ;;
        h) printf 'Usage: %s [-t] (enable C++ tests)\n' "$0"; exit 0 ;;
        *) exit 1 ;;
    esac
done
shift "$((OPTIND - 1))"
[ "$#" -eq 0 ] || { printf 'Unexpected argument: %s\n' "$1" >&2; exit 1; }
cmake -S "$source_dir" -B "$source_dir/bin" \
    -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DTEMPLATE_BUILD_TESTS="$build_tests"
