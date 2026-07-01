#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_qa.sh [options]

Runs repository QA checks in this order:
  1) formatting check
  2) build with GNU compiler
  3) build with Clang compiler
  4) clang-tidy analysis
    5) unified requirements + traceability audit
    6) cppcheck MISRA analysis
    7) coverage + unit test gate (100% line/branch/function)

Options:
  -h, --help                    Show this help message
      --build-type <type>       Build type for compiler checks (default: Release)
      --jobs <n>                Parallel jobs for build/cppcheck (default: half of available CPUs, minimum 1)
      --coverage-timeout <sec>  Timeout passed to coverage run (default: 300)
      --no-clean-builds         Reuse existing QA build directories
      --dont-allow-cppcheck-findings  Fail on MISRA findings (strict mode)

Examples:
  ./run_qa.sh
  ./run_qa.sh --jobs 8
  ./run_qa.sh --build-type Debug --coverage-timeout 600
  ./run_qa.sh --dont-allow-cppcheck-findings
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

si32_sh_ensure_directory_f "${artifacts_dir}"
build_type="Release"
cppcheck_build_type="Release"
jobs="$(si32_sh_detect_default_jobs_f)"
coverage_timeout="300"
clean_builds=1
fail_on_cppcheck_findings=0

build_dir_gnu="${script_dir}/build-qa-gnu"
build_dir_clang="${script_dir}/build-qa-clang"
cppcheck_report="${artifacts_dir}/cppcheck-misra.log"

required_scripts=(
    "${script_dir}/run_format.sh"
    "${script_dir}/run_build.sh"
    "${script_dir}/run_tidy.sh"
    "${script_dir}/run_req_trace_audit.sh"
    "${script_dir}/run_cppcheck.sh"
    "${script_dir}/run_coverage.sh"
)

while (($# > 0)); do
    case "$1" in
    -h | --help)
        usage
        exit 0
        ;;
    --build-type)
        build_type="$2"
        shift 2
        ;;
    --jobs)
        jobs="$2"
        shift 2
        ;;
    --coverage-timeout)
        coverage_timeout="$2"
        shift 2
        ;;
    --no-clean-builds)
        clean_builds=0
        shift
        ;;
    --dont-allow-cppcheck-findings)
        fail_on_cppcheck_findings=1
        shift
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

if ! si32_sh_validate_positive_int_f "${coverage_timeout}" "--coverage-timeout"; then
    exit 1
fi

for script in "${required_scripts[@]}"; do
    if ! si32_sh_require_file_f "${script}" "required script"; then
        exit 1
    fi
done

run_step() {
    local name="$1"
    shift

    echo ""
    echo "-------------------------------------------------------"
    echo "[run_qa.sh] START: ${name}"
    echo "-------------------------------------------------------"

    if "$@"; then
        echo "[run_qa.sh] PASS: ${name}"
    else
        local status=$?
        echo "[run_qa.sh] FAIL: ${name} (exit code: ${status})" >&2
        exit "${status}"
    fi
}

start_epoch="$(date +%s)"

format_cmd=(bash "${script_dir}/run_format.sh")

build_common_args=(
    --type "${build_type}"
    --tests on
)
if [[ "${clean_builds}" -eq 1 ]]; then
    build_common_args+=(--clean)
fi
if [[ -n "${jobs}" ]]; then
    build_common_args+=(--jobs "${jobs}")
fi

build_gnu_cmd=(
    bash "${script_dir}/run_build.sh"
    --compiler gnu
    --build-dir "${build_dir_gnu}"
    "${build_common_args[@]}"
)

build_clang_cmd=(
    bash "${script_dir}/run_build.sh"
    --compiler clang
    --build-dir "${build_dir_clang}"
    "${build_common_args[@]}"
)

tidy_cmd=(
    bash "${script_dir}/run_tidy.sh"
    --build-dir "${build_dir_clang}"
    --no-configure
    --log-file "${artifacts_dir}/clang-tidy.log"
)

req_trace_audit_cmd=(
    bash "${script_dir}/run_req_trace_audit.sh"
    --strict-doc-sync
    --strict-traceability
    --generate-matrix
    --validate-matrix
    --root "${script_dir}"
    --json-out "${artifacts_dir}/req_traceability_combined_audit.json"
    --md-out "${artifacts_dir}/req_traceability_combined_audit.md"
)

# If a coverage report exists from a prior run, feed it to the audit for
# MC/DC completeness (GAP-05) and dead-code detection (GAP-07).
coverage_json=""
for candidate in \
    "${artifacts_dir}/coverage/mcdc-coverage.json" \
    "${artifacts_dir}/mcdc-coverage.json" \
    "${artifacts_dir}/coverage/coverage.json" \
    "${artifacts_dir}/coverage.json"
do
    if [[ -f "${candidate}" ]]; then
        coverage_json="${candidate}"
        req_trace_audit_cmd+=(--coverage-json "${coverage_json}")
        break
    fi
done

cppcheck_cmd=(
    bash "${script_dir}/run_cppcheck.sh"
    --output "${cppcheck_report}"
    --type "${cppcheck_build_type}"
)
if [[ "${fail_on_cppcheck_findings}" -eq 1 ]]; then
    cppcheck_cmd+=(--fail-on-findings)
fi
if [[ -n "${jobs}" ]]; then
    cppcheck_cmd+=(--jobs "${jobs}")
fi

coverage_cmd=(
    bash "${script_dir}/run_coverage.sh"
    --threshold-line 100
    --threshold-branch 100
    --threshold-func 100
    --threshold-decision 100
    --timeout "${coverage_timeout}"
    --clean
)

echo "[run_qa.sh] Repository: ${script_dir}"
echo "[run_qa.sh] Build type: ${build_type}"
if [[ -n "${jobs}" ]]; then
    echo "[run_qa.sh] Jobs: ${jobs}"
fi
echo "[run_qa.sh] Coverage timeout: ${coverage_timeout}s"
echo "[run_qa.sh] cppcheck build type: ${cppcheck_build_type}"
if [[ "${fail_on_cppcheck_findings}" -eq 1 ]]; then
    echo "[run_qa.sh] cppcheck mode: strict (fail on MISRA findings)"
else
    echo "[run_qa.sh] cppcheck mode: allow MISRA findings (warning only)"
fi
if [[ -n "${coverage_json}" ]]; then
    echo "[run_qa.sh] Requirements audit coverage JSON: ${coverage_json}"
else
    echo "[run_qa.sh] Requirements audit coverage JSON: none found (audit will run without coverage evidence)"
fi

run_step "Format check" "${format_cmd[@]}"
run_step "Build (GNU)" "${build_gnu_cmd[@]}"
run_step "Build (Clang)" "${build_clang_cmd[@]}"
run_step "clang-tidy" "${tidy_cmd[@]}"
run_step "Unified requirements + traceability audit" "${req_trace_audit_cmd[@]}"
run_step "cppcheck MISRA" "${cppcheck_cmd[@]}"

if [[ -f "${cppcheck_report}" ]]; then
    misra_findings="$(grep -Eic 'misra-c2012-[0-9]+\.[0-9]+' "${cppcheck_report}" || true)"
    if [[ "${misra_findings}" -gt 0 ]]; then
        echo "[run_qa.sh] WARNING: cppcheck reported ${misra_findings} MISRA finding(s). Review documented deviations and ${cppcheck_report}."
    fi
fi

run_step "Coverage + unit tests (100% gate)" "${coverage_cmd[@]}"

end_epoch="$(date +%s)"
elapsed="$((end_epoch - start_epoch))"

echo ""
echo "-------------------------------------------------------"
echo "[run_qa.sh] [OK] ALL QA CHECKS PASSED"
echo "[run_qa.sh] Total time: ${elapsed}s"
echo "-------------------------------------------------------"
