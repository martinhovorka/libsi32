#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_cppcheck.sh [options]

Runs cppcheck with the MISRA C:2012 addon for this repository.
The script first configures/builds with the GNU compiler to generate
compile_commands.json for project-based analysis.

Options:
-h, --help               Show this help message
--build-dir <dir>        Build directory for GNU compile database (default: ./build-cppcheck)
--type <type>            CMake build type for the compile-database build (default: Release)
--src-dir <dir>          Source directory to analyze (repeatable, default: ./src)
--include-dir <dir>      Include directory for analysis (repeatable, default: ./si32)
--suppress <id>          Suppression id (repeatable)
--jobs <n>               Parallel jobs passed to build/cppcheck (default: half of available CPUs, minimum 1)
--output <path>          Output report path (default: ./artifacts/cppcheck-misra.log)
--fail-on-findings       Exit non-zero if MISRA findings are present
--cppcheck-arg <arg>     Extra argument passed to cppcheck (repeatable)

Examples:
./run_cppcheck.sh
./run_cppcheck.sh --jobs 8 --output artifacts/cppcheck-misra.log
./run_cppcheck.sh --cppcheck-arg --verbose --fail-on-findings
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"
output_file="${artifacts_dir}/cppcheck-misra.log"

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

jobs="$(si32_sh_detect_default_jobs_f)"
fail_on_findings=0
build_dir="${script_dir}/build-cppcheck"
build_type="Release"

# Defaults aligned with docs/MVR-LIBSI32-001_MISRA-Violation-Summary.md guidance.
declare -a src_dirs=("${script_dir}/src")
declare -a include_dirs=("${script_dir}/si32")
declare -a suppressions=(
    "variableScope"
    "checkersReport"
)
declare -a cppcheck_extra_args=()

while (($# > 0)); do
    case "$1" in
    -h | --help)
        usage
        exit 0
        ;;
    --build-dir)
        build_dir="$2"
        shift 2
        ;;
    --type)
        build_type="$2"
        shift 2
        ;;
    --src-dir)
        src_dirs+=("$2")
        shift 2
        ;;
    --include-dir)
        include_dirs+=("$2")
        shift 2
        ;;
    --suppress)
        suppressions+=("$2")
        shift 2
        ;;
    --jobs)
        jobs="$2"
        shift 2
        ;;
    --output)
        output_file="$2"
        shift 2
        ;;
    --fail-on-findings)
        fail_on_findings=1
        shift
        ;;
    --cppcheck-arg)
        cppcheck_extra_args+=("$2")
        shift 2
        ;;
    *)
        echo "Unknown option: $1" >&2
        usage
        exit 1
        ;;
    esac
done

if ! si32_sh_validate_positive_int_f "${jobs}" "--jobs"; then
    exit 1
fi

if ! si32_sh_require_command_f cppcheck; then
    exit 1
fi

if ! si32_sh_require_file_f "${script_dir}/run_build.sh" "required build script"; then
    exit 1
fi

for dir in "${include_dirs[@]}"; do
    if ! si32_sh_require_directory_f "${dir}" "include directory"; then
        exit 1
    fi
done

for dir in "${src_dirs[@]}"; do
    if ! si32_sh_require_directory_f "${dir}" "source directory"; then
        exit 1
    fi
done

build_cmd=(
    bash "${script_dir}/run_build.sh"
    --compiler gnu
    --build-dir "${build_dir}"
    --type "${build_type}"
    --tests off
)

if [[ -n "${jobs}" ]]; then
    build_cmd+=(--jobs "${jobs}")
fi

echo "[run_cppcheck.sh] Preparing GNU build for compile database"
"${build_cmd[@]}"

project_file="${build_dir}/compile_commands.json"
cppcheck_build_dir="${build_dir}/cppcheck"

if ! si32_sh_require_file_f "${project_file}" "compile database"; then
    exit 1
fi

si32_sh_ensure_directory_f "${cppcheck_build_dir}"
si32_sh_ensure_parent_dir_f "${output_file}"

cppcheck_cmd=(
    cppcheck
    --enable=all
    --addon=misra
    --check-level=exhaustive
    --safety
    --inconclusive
    --force
    --std=c99
    --inline-suppr
    --language=c
    # Enable analysis-only paths in headers (for example SI32_STATIC_ASSERT),
    # so cppcheck evaluates intent without requiring broad suppressions.
    # Real C99/C11 compile-time assertions remain active in normal builds.
    -D__CPPCHECK__
    "--template={\n\t\"file\":\"{file}\",\n\t\"line\":\"{line}\",\n\t\"column\":\"{column}\",\n\t\"severity\":\"{severity}\",\n\t\"message\":\"{message}\",\n\t\"id\":\"{id}\",\n\t\"cwe\":\"{cwe}\",\n\t\"callstack\":\"{callstack}\",\n\t\"inconclusive\":\"{inconclusive:text}\",\n\t\"code\":\"{code}\"\n}\n"
    "--project=${project_file}"
    "--cppcheck-build-dir=${cppcheck_build_dir}"
)

if [[ -n "${jobs}" ]]; then
    cppcheck_cmd+=(-j "${jobs}")
fi

for suppression in "${suppressions[@]}"; do
    cppcheck_cmd+=("--suppress=${suppression}")
done

for include_dir in "${include_dirs[@]}"; do
    cppcheck_cmd+=(-I "${include_dir}")
done

for src_dir in "${src_dirs[@]}"; do
    cppcheck_cmd+=("--file-filter=${src_dir}/*")
done

if ((${#cppcheck_extra_args[@]} > 0)); then
    cppcheck_cmd+=("${cppcheck_extra_args[@]}")
fi

echo "[run_cppcheck.sh] Running cppcheck MISRA analysis"
echo "[run_cppcheck.sh] Standard: c99"
echo "[run_cppcheck.sh] Build type: ${build_type}"
echo "[run_cppcheck.sh] GNU build dir: ${build_dir}"
echo "[run_cppcheck.sh] Cppcheck project: ${project_file}"
echo "[run_cppcheck.sh] Cppcheck cache dir: ${cppcheck_build_dir}"
echo "[run_cppcheck.sh] Include dirs: ${include_dirs[*]}"
echo "[run_cppcheck.sh] Source dirs: ${src_dirs[*]}"
echo "[run_cppcheck.sh] Report: ${output_file}"

set +e
"${cppcheck_cmd[@]}" >"${output_file}" 2>&1
cppcheck_status=$?
set -e

misra_findings="$(grep -Eic 'misra-c2012-[0-9]+\.[0-9]+' "${output_file}" || true)"
undocumented_misra_findings="$(grep -Ei 'misra-c2012-[0-9]+\.[0-9]+' "${output_file}" \
    | grep -Eiv 'misra-c2012-(15\.5|8\.7)' \
    | wc -l || true)"

echo "[run_cppcheck.sh] MISRA findings detected: ${misra_findings}"
echo "[run_cppcheck.sh] Undocumented MISRA findings (excluding Rule 15.5, Rule 8.7): ${undocumented_misra_findings}"

echo "[run_cppcheck.sh] Done (cppcheck exit code: ${cppcheck_status})"

if [[ "${cppcheck_status}" -ne 0 ]]; then
    echo "[run_cppcheck.sh] cppcheck reported a non-zero exit status." >&2
    exit "${cppcheck_status}"
fi

if [[ "${undocumented_misra_findings}" -gt 0 ]]; then
    echo "[run_cppcheck.sh] FAIL: ${undocumented_misra_findings} undocumented MISRA violation(s) detected (permitted deviations: Rule 15.5, Rule 8.7 only)." >&2
    exit 2
fi

if [[ "${fail_on_findings}" -eq 1 ]] && [[ "${misra_findings}" -gt 0 ]]; then
    echo "[run_cppcheck.sh] Failing due to MISRA findings (--fail-on-findings enabled)." >&2
    exit 2
fi
