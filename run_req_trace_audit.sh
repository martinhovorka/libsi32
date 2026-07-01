#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_req_trace_audit.sh [options]

Runs unified requirements and traceability automation using
scripts/requirement_and_traceability_audit.py.

Options:
  -h, --help                Show this help message
      --root <path>         Repository root (default: script directory)
      --json-out <path>     JSON report path (default: ./artifacts/req_traceability_combined_audit.json)
      --md-out <path>       Markdown report path (default: ./artifacts/req_traceability_combined_audit.md)
      --strict-doc-sync     Treat docs/API-LIBSI32-001_Complete-Function-Reference.md mismatches as hard failures
      --strict-traceability Treat attribute traceability mismatches as hard failures
      --generate-matrix     Regenerate docs/TTM-LIBSI32-001_Test-Traceability-Matrix.md before audit
      --validate-matrix     Validate matrix generation inputs before audit
      --report-only         Always exit 0 after generating reports
      --skip-git            Disable git-dependent checks (change-impact, CM baseline)
      --require-clean-git   Promote dirty working tree to CRITICAL (DO-178C §7.2)
      --coverage-json <path> Path to gcovr JSON coverage report for MC/DC and dead-code checks
      --phases <n,n,...>    Run only specified phase numbers (1-10). Default: all

Examples:
  ./run_req_trace_audit.sh
  ./run_req_trace_audit.sh --report-only
  ./run_req_trace_audit.sh --generate-matrix --validate-matrix
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
repo_root="${script_dir}"
json_out="artifacts/req_traceability_combined_audit.json"
md_out="artifacts/req_traceability_combined_audit.md"
strict_doc_sync=0
strict_traceability=0
generate_matrix=0
validate_matrix=0
report_only=0
skip_git=0
require_clean_git=0
coverage_json=""
phases=""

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
    --root)
        repo_root="$2"
        shift 2
        ;;
    --json-out)
        json_out="$2"
        shift 2
        ;;
    --md-out)
        md_out="$2"
        shift 2
        ;;
    --strict-doc-sync)
        strict_doc_sync=1
        shift
        ;;
    --strict-traceability)
        strict_traceability=1
        shift
        ;;
    --generate-matrix)
        generate_matrix=1
        shift
        ;;
    --validate-matrix)
        validate_matrix=1
        shift
        ;;
    --report-only)
        report_only=1
        shift
        ;;
    --skip-git)
        skip_git=1
        shift
        ;;
    --require-clean-git)
        require_clean_git=1
        shift
        ;;
    --coverage-json)
        coverage_json="$2"
        shift 2
        ;;
    --phases)
        phases="$2"
        shift 2
        ;;
    *)
        echo "Unknown option: $1" >&2
        usage
        exit 1
        ;;
    esac
done

if ! si32_sh_require_directory_f "${repo_root}" "repository root"; then
    exit 1
fi

if ! si32_sh_require_command_f python3; then
    exit 1
fi

audit_script="${script_dir}/scripts/requirement_and_traceability_audit.py"
if ! si32_sh_require_file_f "${audit_script}" "unified audit script"; then
    exit 1
fi

si32_sh_ensure_parent_dir_f "${json_out}"
si32_sh_ensure_parent_dir_f "${md_out}"

cmd=(
    python3 "${audit_script}"
    --root "${repo_root}"
    --json-out "${json_out}"
    --md-out "${md_out}"
)

if [[ "${strict_doc_sync}" -eq 1 ]]; then
    cmd+=(--strict-doc-sync)
fi

if [[ "${strict_traceability}" -eq 1 ]]; then
    cmd+=(--strict-traceability)
fi

if [[ "${generate_matrix}" -eq 1 ]]; then
    cmd+=(--generate-matrix)
fi

if [[ "${validate_matrix}" -eq 1 ]]; then
    cmd+=(--validate-matrix)
fi

if [[ "${report_only}" -eq 1 ]]; then
    cmd+=(--report-only)
fi

if [[ "${skip_git}" -eq 1 ]]; then
    cmd+=(--skip-git)
fi

if [[ "${require_clean_git}" -eq 1 ]]; then
    cmd+=(--require-clean-git)
fi

if [[ -n "${coverage_json}" ]]; then
    if ! si32_sh_require_file_f "${coverage_json}" "coverage JSON report"; then
        exit 1
    fi

    cmd+=(--coverage-json "${coverage_json}")
fi

if [[ -n "${phases}" ]]; then
    cmd+=(--phases "${phases}")
fi

echo "[run_req_trace_audit.sh] Running unified requirements + traceability audit"
"${cmd[@]}"
echo "[run_req_trace_audit.sh] Done"
