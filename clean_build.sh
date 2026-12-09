#!/bin/sh
# Rebuild the optional C++ target. Default to two concurrent jobs.
set -eu
source_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
jobs=2
verbose=OFF
while getopts "vj:h" opt; do
    case "$opt" in
        v) verbose=ON ;;
        j) jobs=$OPTARG ;;
        h) printf 'Usage: %s [-v] [-j positive-integer]\n' "$0"; exit 0 ;;
        *) exit 1 ;;
    esac
done
shift "$((OPTIND - 1))"
[ "$#" -eq 0 ] || { printf 'Unexpected argument: %s\n' "$1" >&2; exit 1; }
case "$jobs" in
    ''|*[!0-9]*|0) printf 'Job count must be a positive integer.\n' >&2; exit 1 ;;
esac
if ! [ "$jobs" -gt 0 ] 2>/dev/null; then
    printf 'Job count must be a positive integer.\n' >&2
    exit 1
fi
set -- --build "$source_dir/bin" --config Debug --clean-first --parallel "$jobs"
if [ "$verbose" = ON ]; then set -- "$@" --verbose; fi
cmake "$@"
