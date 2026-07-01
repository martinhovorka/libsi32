#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_format.sh [--check] [--help]

Formats project C source/header files using clang-format global configuration lookup.

Options:
  --check   Check formatting only (no file changes)
  -h, --help
            Show this help message
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
mode="format"
style_args=(--style=file --fallback-style=none)

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

while (($# > 0)); do
    case "$1" in
    --check)
        mode="check"
        shift
        ;;
    -h | --help)
        usage
        exit 0
        ;;
    *)
        echo "Unknown option: $1" >&2
        usage
        exit 1
        ;;
    esac
done

if ! si32_sh_require_command_f clang-format; then
    exit 1
fi

declare -a files=()

if [[ -f "${script_dir}/si32.h" ]]; then
    files+=("${script_dir}/si32.h")
fi

for dir in "${script_dir}/include" "${script_dir}/src" "${script_dir}/tests"; do
    if [[ -d "${dir}" ]]; then
        while IFS= read -r -d '' file; do
            files+=("${file}")
        done < <(find "${dir}" -type f \( -name '*.h' -o -name '*.c' \) -print0 | sort -z)
    fi
done

if ((${#files[@]} == 0)); then
    echo "No C source/header files found to process."
    exit 0
fi

echo "[run_format.sh] Using style: file (global clang-format configuration lookup)"
echo "[run_format.sh] Files: ${#files[@]}"

if [[ "${mode}" == "check" ]]; then
    clang-format --dry-run --Werror "${style_args[@]}" "${files[@]}"
    echo "[run_format.sh] Formatting check passed"
else
    clang-format -i "${style_args[@]}" "${files[@]}"
    echo "[run_format.sh] Formatting complete"
fi
