#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_tidy.sh [options]

Runs clang-tidy for this codebase using .clang-tidy.

Options:
-h, --help              Show this help message
-b, --build-dir <dir>   Build directory with compile_commands.json (default: ./build)
-t, --type <type>       CMake build type used when configuring (default: Release)
--log-file <path>       Log file path (default: ./artifacts/clang-tidy.log)
--fix                   Apply fixes in-place where supported by clang-tidy
--fix-errors            Apply fixes even if clang-tidy reports compile errors (implies --fix)
--reconfigure           Re-run CMake configure to regenerate compile_commands.json
--no-configure          Do not run CMake configure automatically
--cmake-arg <arg>       Extra argument passed to CMake configure (repeatable)
--tidy-arg <arg>        Extra argument passed to clang-tidy (repeatable)

Examples:
./run_tidy.sh
./run_tidy.sh --log-file ./artifacts/clang-tidy.log
./run_tidy.sh --reconfigure --type Debug
./run_tidy.sh --fix --tidy-arg -checks=bugprone-* --tidy-arg -warnings-as-errors=*
./run_tidy.sh --fix-errors --tidy-arg -checks=hicpp-uppercase-literal-suffix
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"
build_dir="${script_dir}/build"
build_type="Release"
log_file="${artifacts_dir}/clang-tidy.log"
do_fix=0
do_fix_errors=0
reconfigure=0
do_configure=1

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

# Match project tree only; keep analysis focused on this repository.
header_filter="^${script_dir}/(si32|src)(/.*)?$|^${script_dir}/si32\.h$"

declare -a cmake_args=()
declare -a tidy_args=()
declare -a files=()

while (($# > 0)); do
    case "$1" in
    -h | --help)
        usage
        exit 0
        ;;
    -b | --build-dir)
        build_dir="$2"
        shift 2
        ;;
    -t | --type)
        build_type="$2"
        shift 2
        ;;
    --log-file)
        log_file="$2"
        shift 2
        ;;
    --fix)
        do_fix=1
        shift
        ;;
    --fix-errors)
        do_fix=1
        do_fix_errors=1
        shift
        ;;
    --reconfigure)
        reconfigure=1
        shift
        ;;
    --no-configure)
        do_configure=0
        shift
        ;;
    --cmake-arg)
        cmake_args+=("$2")
        shift 2
        ;;
    --tidy-arg)
        tidy_args+=("$2")
        shift 2
        ;;
    *)
        echo "Unknown option: $1" >&2
        usage
        exit 1
        ;;
    esac
done

si32_sh_ensure_parent_dir_f "${log_file}"
: >"${log_file}"

{
    echo "[run_tidy.sh] Started: $(si32_sh_now_utc_iso8601_f)"
    echo "[run_tidy.sh] Repo: ${script_dir}"
    echo "[run_tidy.sh] Build dir: ${build_dir}"
} >>"${log_file}"

if ! si32_sh_require_command_f clang-tidy; then
    exit 1
fi

if ! si32_sh_require_file_f "${script_dir}/.clang-tidy" ".clang-tidy configuration"; then
    exit 1
fi

need_configure=0
if [[ ! -f "${build_dir}/compile_commands.json" ]]; then
    need_configure=1
fi
if [[ "${reconfigure}" -eq 1 ]]; then
    need_configure=1
fi

if [[ "${need_configure}" -eq 1 ]]; then
    if [[ "${do_configure}" -ne 1 ]]; then
        echo "Error: compile_commands.json not available in '${build_dir}' and --no-configure was set." >&2
        exit 1
    fi

    if ! si32_sh_require_command_f cmake; then
        exit 1
    fi

    si32_sh_ensure_directory_f "${build_dir}"

    configure_cmd=(
        cmake
        -S "${script_dir}"
        -B "${build_dir}"
        -DCMAKE_BUILD_TYPE="${build_type}"
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
        -DSI32_BUILD_TESTS=OFF
    )

    if ((${#cmake_args[@]} > 0)); then
        configure_cmd+=("${cmake_args[@]}")
    fi

    echo "[run_tidy.sh] Configuring CMake (type=${build_type}, tests=OFF)" | tee -a "${log_file}"
    "${configure_cmd[@]}" 2>&1 | tee -a "${log_file}"
fi

tidy_build_dir="${build_dir}"
compile_db_path="${build_dir}/compile_commands.json"

if ! si32_sh_require_file_f "${compile_db_path}" "compile database"; then
    exit 1
fi

if grep -q -- '-fanalyzer' "${compile_db_path}"; then
    if ! si32_sh_require_command_f python3; then
        echo "Error: compile_commands.json contains '-fanalyzer' but python3 is unavailable to prepare a clang-tidy-safe database." >&2
        exit 1
    fi

    tidy_build_dir="${build_dir}/clang-tidy-db"
    si32_sh_ensure_directory_f "${tidy_build_dir}"

    if ! removed_flags_count="$({
        python3 - "${compile_db_path}" "${tidy_build_dir}/compile_commands.json" <<'PY'
import json
import shlex
import sys

source_path, target_path = sys.argv[1], sys.argv[2]
flags_to_strip = {"-fanalyzer"}

with open(source_path, "r", encoding="utf-8") as handle:
    entries = json.load(handle)

removed = 0
for entry in entries:
    if isinstance(entry.get("arguments"), list):
        args = entry["arguments"]
        filtered_args = [arg for arg in args if arg not in flags_to_strip]
        removed += len(args) - len(filtered_args)
        entry["arguments"] = filtered_args
        entry.pop("command", None)
    elif isinstance(entry.get("command"), str):
        args = shlex.split(entry["command"])
        filtered_args = [arg for arg in args if arg not in flags_to_strip]
        removed += len(args) - len(filtered_args)
        entry["command"] = shlex.join(filtered_args)

with open(target_path, "w", encoding="utf-8") as handle:
    json.dump(entries, handle, indent=2)
    handle.write("\n")

print(removed)
PY
    } 2>>"${log_file}")"; then
        echo "Error: failed to prepare clang-tidy-safe compilation database. See log: ${log_file}" >&2
        exit 1
    fi

    echo "[run_tidy.sh] Prepared clang-tidy-safe compile_commands.json (removed ${removed_flags_count} unsupported flag entries)" | tee -a "${log_file}"
fi

if [[ -d "${script_dir}/src" ]]; then
    while IFS= read -r -d '' file; do
        files+=("${file}")
    done < <(find "${script_dir}/src" -type f -name '*.c' -print0 | sort -z)
fi

if ((${#files[@]} == 0)); then
    echo "[run_tidy.sh] No translation units found to lint." | tee -a "${log_file}"
    exit 0
fi

tidy_cmd=(
    clang-tidy
    -p "${tidy_build_dir}"
    --header-filter="${header_filter}"
    --quiet
)

if [[ "${do_fix}" -eq 1 ]]; then
    tidy_cmd+=(--fix)
fi

if [[ "${do_fix_errors}" -eq 1 ]]; then
    tidy_cmd+=(--fix-errors)
fi

if ((${#tidy_args[@]} > 0)); then
    tidy_cmd+=("${tidy_args[@]}")
fi

echo "[run_tidy.sh] Running clang-tidy on ${#files[@]} translation units" | tee -a "${log_file}"

set +e
"${tidy_cmd[@]}" "${files[@]}" 2>&1 | tee -a "${log_file}"
tidy_status=${PIPESTATUS[0]}
set -e

if [[ "${tidy_status}" -ne 0 ]]; then
    echo "[run_tidy.sh] clang-tidy finished with status ${tidy_status}. See log: ${log_file}" | tee -a "${log_file}"
    exit "${tidy_status}"
fi

echo "[run_tidy.sh] Done (log: ${log_file})" | tee -a "${log_file}"
