#!/usr/bin/env bash
# Runs one command of upstream's check target (test.pl, a shell suite through simple_test_driver.sh,
# or an htscodecs .test script) as the Makefile runs it: from a copy of the source tree's test
# folder, with the programs where the scripts look for them.
#
#  upstream_driver.sh --tools TOOL... --tree TESTDIR_FILE [PROGRAM AS]... \
#      [--into FOLDER FILE...]... -- DIR COMMAND [ARG]...
#
# Each TOOL, TESTDIR_FILE, PROGRAM and FILE is an $(rlocationpath) under TEST_SRCDIR. Each TOOL is
# linked into one folder under its file name, and PATH is that folder alone, so a program the tests
# don't declare fails to start rather than coming from the host. The shell running this script is
# the one host program there, as bash and sh. The folder holding TESTDIR_FILE, bar this script and
# the tools, is copied to the same path (test or htscodecs/tests) under TEST_TMPDIR, which stands in
# for the source root: the scripts write temporaries beside their inputs, and test.pl finds the
# programs from its own path. Each PROGRAM is linked at AS (bgzip, test/test_view), and each FILE
# after --into is linked into FOLDER under its own name; a --into list runs to the next --into or
# the --. COMMAND then runs in DIR, relative to that root, with TMPDIR set to TEST_TMPDIR.
set -euo pipefail

usage() {
    echo "usage: $0 --tools TOOL... --tree TESTDIR_FILE [PROGRAM AS]... -- DIR COMMAND [ARG]..." >&2
    exit 1
}
if [ $# -lt 1 ] || [ "$1" != "--tools" ] || [ -z "${TEST_SRCDIR:-}" ] ||
    [ -z "${TEST_TMPDIR:-}" ]; then
    usage
fi
shift
tools=()
while [ $# -gt 0 ] && [ "$1" != "--tree" ]; do
    # rules_python gives its interpreter's short_path, which starts "../" in another repository.
    tools+=("$TEST_SRCDIR/${1#../}")
    shift
done
if [ $# -lt 2 ]; then
    usage
fi
shift

# The declared tool called $1, by path: PATH doesn't name them yet.
tool() {
    local t
    for t in "${tools[@]}"; do
        if [ "${t##*/}" = "$1" ]; then
            echo "$t"
            return
        fi
    done
    echo "$0: no $1 among the --tools" >&2
    exit 1
}
ln="$(tool ln)"
bin="$TEST_TMPDIR/bin"
"$(tool rm)" -rf "$bin"
"$(tool mkdir)" -p "$bin"
for t in "${tools[@]}"; do
    # A missing tool fails here, not as a script's skipped case.
    if [ ! -x "$t" ]; then
        echo "$0: $t is not an executable file" >&2
        exit 1
    fi
    case "${t##*/}" in
        perl | python3)
            # A script, not a link: the interpreter finds its library from the path it is started
            # by.
            printf '#!%s\nexec %q "$@"\n' "$BASH" "$t" > "$bin/${t##*/}"
            "$(tool chmod)" +x "$bin/${t##*/}"
            # test_hfile_libcurl skips every case, and passes, if python3 --version fails.
            if ! "$bin/${t##*/}" --version > /dev/null; then
                echo "$0: $t doesn't start" >&2
                exit 1
            fi
            ;;
        *) "$ln" -s "$t" "$bin/${t##*/}" ;;
    esac
done
"$ln" -s "$BASH" "$bin/bash"
"$ln" -s "$BASH" "$bin/sh"
PATH="$bin"
export PATH

root="$TEST_TMPDIR/source"
rm -rf "$root"
# The rlocationpath's first part names the repository (htslib+, or _main); the rest of its folder
# is the folder's path in the source tree.
dir="${1%/*}"
case "$dir" in
    */*) dest="${dir#*/}" ;;
    *)
        echo "$0: $1 is not in a folder of a repository" >&2
        exit 1
        ;;
esac
mkdir -p "$root/$dest"
src="$TEST_SRCDIR/$dir"
# That folder also holds this script, which isn't upstream's.
entries=()
shopt -s dotglob
for entry in "$src"/*; do
    if [ "${entry##*/}" != "${0##*/}" ]; then
        entries+=("${entry##*/}")
    fi
done
shopt -u dotglob
(cd "$src" && cp -RL -- "${entries[@]}" "$root/$dest/")
chmod -R u+w "$root/$dest"
shift

while [ $# -gt 0 ] && [ "$1" != "--" ]; do
    if [ "$1" = "--into" ]; then
        if [ $# -lt 2 ]; then
            echo "$0: --into has no FOLDER" >&2
            exit 1
        fi
        folder="$root/$2"
        shift 2
        mkdir -p "$folder"
        while [ $# -gt 0 ] && [ "${1#--}" = "$1" ]; do
            rm -f "$folder/${1##*/}"
            ln -s "$TEST_SRCDIR/$1" "$folder/${1##*/}"
            shift
        done
        continue
    fi
    if [ $# -lt 2 ]; then
        echo "$0: $1 has no AS path" >&2
        exit 1
    fi
    as="$root/$2"
    mkdir -p "${as%/*}"
    rm -f "$as"
    ln -s "$TEST_SRCDIR/$1" "$as"
    shift 2
done
if [ $# -lt 3 ]; then
    echo "$0: no -- DIR COMMAND" >&2
    exit 1
fi
shift

cd "$root/$1"
shift
export TMPDIR="$TEST_TMPDIR"
exec "$@"
