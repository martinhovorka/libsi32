#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_suppress.sh [options]

Scans ./src and ./si32 for lines containing "cppcheck-suppress"
and writes all matches to ./artifacts/cppcheck-suppress.txt.

Options:
  -h, --help          Show this help message
  --output <path>     Output file path (default: ./artifacts/cppcheck-suppress.txt)

Example:
    ./run_suppress.sh
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"
output_file="${artifacts_dir}/cppcheck-suppress.txt"

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

while (($# > 0)); do
    case "$1" in
    -h | --help)
        usage
        exit 0
        ;;
    --output)
        output_file="$2"
        shift 2
        ;;
    *)
        echo "Unknown option: $1" >&2
        usage
        exit 1
        ;;
    esac
done

if ! si32_sh_require_directory_f "${script_dir}/src" "source directory"; then
    exit 1
fi

if ! si32_sh_require_directory_f "${script_dir}/si32" "include directory"; then
    exit 1
fi

if ! si32_sh_require_command_f grep; then
    exit 1
fi

if ! si32_sh_require_command_f mktemp; then
    exit 1
fi

if ! si32_sh_require_command_f sort; then
    exit 1
fi

si32_sh_ensure_parent_dir_f "${output_file}"

tmp_file="$(mktemp)"
trap 'rm -f -- "${tmp_file}"' EXIT

(
    cd -- "${script_dir}"
    grep -RIn --binary-files=without-match -- "cppcheck-suppress" src si32 >"${tmp_file}" || true
)

LC_ALL=C sort -u -- "${tmp_file}" >"${output_file}"

match_count="$(wc -l <"${output_file}" | tr -d '[:space:]')"
echo "[run_suppress.sh] Wrote ${match_count} match(es) to ${output_file}"
