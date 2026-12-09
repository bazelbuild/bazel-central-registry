#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

output=$1
alignment_source=$2
node_source=$3
shift 3
compiler=("$@")

# Upstream's probes deliberately fail a static assertion. Its template arguments
# contain the values measured by the target compiler.
probe() {
    local pattern=$1 diagnostic
    shift
    if diagnostic=$("${compiler[@]}" -fno-diagnostics-color -c -o /dev/null "$@" 2>&1); then
        printf 'Expected the compiler probe to fail (%s).\n%s\n' "$*" "$diagnostic" >&2
        return 1
    fi
    if [[ $diagnostic =~ $pattern ]]; then
        printf '%s\n' "${BASH_REMATCH[1]}"
    else
        printf 'Missing compiler probe result (%s).\n%s\n' "$*" "$diagnostic" >&2
        return 1
    fi
}

# Follow cmake/get_container_node_sizes.cmake: one representative type per alignment.
types=()
alignment_pattern='align_of<[^,<>]+,[[:space:]]*([1-9][0-9]*)[uUlL]*[[:space:]]*>'
for type in char bool short int long LONG_LONG float double LONG_DOUBLE; do
    alignment=$(probe "$alignment_pattern" "-DTEST_TYPE=$type" "$alignment_source")
    if [[ -z ${types[$alignment]:-} ]]; then
        types[$alignment]=$type
    fi
done

header=('// Generated with the target C++ toolchain.')
integer_separator='[uUlL]*[[:space:]]*,[[:space:]]*'
while read -r container macro; do
    trait=${container}_node_size
    header+=("namespace detail {" "template <std::size_t Alignment> struct $trait;")
    for alignment in "${!types[@]}"; do
        node_pattern="node_size_of<[[:space:]]*${alignment}${integer_separator}([1-9][0-9]*)${integer_separator}true[[:space:]]*>"
        size=$(probe "$node_pattern" "-D${macro}_CONTAINER=1" "-DTEST_TYPE=${types[$alignment]}" "$node_source")
        header+=("template <> struct $trait<$alignment> : std::integral_constant<std::size_t, $size> {};")
    done
    header+=("} // namespace detail" "template <typename T>" "struct $trait : std::integral_constant<std::size_t,"
             "    detail::$trait<alignof(T)>::value + sizeof(T)> {};" "")
done <<'CONTAINERS'
forward_list         FORWARD_LIST
list                 LIST
set                  SET
multiset             MULTISET
unordered_set        UNORDERED_SET
unordered_multiset   UNORDERED_MULTISET
map                  MAP
multimap             MULTIMAP
unordered_map        UNORDERED_MAP
unordered_multimap   UNORDERED_MULTIMAP
shared_ptr_stateless SHARED_PTR_STATELESS
shared_ptr_stateful  SHARED_PTR_STATEFUL
CONTAINERS

printf '%s\n' "${header[@]}" > "$output"
