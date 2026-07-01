#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# libsi32 -- Coverage Report Generation Script
# ---------------------------------------------------------------------------
# Compliance: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4
# Target: 100% line, branch, function coverage
# ---------------------------------------------------------------------------
# Usage:
#   ./run_coverage.sh [OPTIONS]
#
# Options:
#   --threshold-line N     Line coverage threshold (default: 100)
#   --threshold-branch N   Branch coverage threshold (default: 100)
#   --threshold-func N     Function coverage threshold (default: 100)
#   --threshold-decision N Decision (MC/DC) coverage threshold (default: 100)
#   --build-dir DIR        Build directory (default: build-coverage)
#   --html                 Generate HTML report (default: yes)
#   --xml                  Generate XML report (default: yes)
#   --clean                Clean build directory before building
#   --timeout N            Overall suite timeout in seconds (default: 300)
#   --help                 Show this help
# ---------------------------------------------------------------------------

set -euo pipefail

# --- Defaults --------------------------------------------------------------

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

THRESHOLD_LINE=100
THRESHOLD_BRANCH=100
THRESHOLD_FUNC=100
THRESHOLD_DECISION=100
BUILD_DIR="build-coverage"
BUILD_JOBS="$(si32_sh_detect_default_jobs_f)"
GENERATE_HTML=1
GENERATE_XML=1
CLEAN=0
SUITE_TIMEOUT=300
PROJECT_ROOT="${script_dir}"
ARTIFACTS_DIR="${PROJECT_ROOT}/artifacts"
BUILD_DIR_PATH="${PROJECT_ROOT}/${BUILD_DIR}"

# --- Parse Arguments ------------------------------------------------------

while [[ $# -gt 0 ]]; do
    case "$1" in
    --threshold-line)
        THRESHOLD_LINE="$2"
        shift 2
        ;;
    --threshold-branch)
        THRESHOLD_BRANCH="$2"
        shift 2
        ;;
    --threshold-func)
        THRESHOLD_FUNC="$2"
        shift 2
        ;;
    --threshold-decision)
        THRESHOLD_DECISION="$2"
        shift 2
        ;;
    --build-dir)
        BUILD_DIR="$2"
        shift 2
        ;;
    --html)
        GENERATE_HTML=1
        shift
        ;;
    --xml)
        GENERATE_XML=1
        shift
        ;;
    --clean)
        CLEAN=1
        shift
        ;;
    --timeout)
        SUITE_TIMEOUT="$2"
        shift 2
        ;;
    --help)
        sed -n '2,/^# ---/p' "${BASH_SOURCE[0]}" | grep '^#' | sed 's/^# //'
        exit 0
        ;;
    *)
        echo "Unknown option: $1"
        exit 1
        ;;
    esac
done

if [[ "${BUILD_DIR}" == /* ]]; then
    BUILD_DIR_PATH="${BUILD_DIR}"
else
    BUILD_DIR_PATH="${PROJECT_ROOT}/${BUILD_DIR}"
fi

if ! si32_sh_validate_non_negative_int_f "${THRESHOLD_LINE}" "--threshold-line"; then
    exit 1
fi

if ! si32_sh_validate_non_negative_int_f "${THRESHOLD_BRANCH}" "--threshold-branch"; then
    exit 1
fi

if ! si32_sh_validate_non_negative_int_f "${THRESHOLD_FUNC}" "--threshold-func"; then
    exit 1
fi

if ! si32_sh_validate_non_negative_int_f "${THRESHOLD_DECISION}" "--threshold-decision"; then
    exit 1
fi

if ! si32_sh_validate_positive_int_f "${SUITE_TIMEOUT}" "--timeout"; then
    exit 1
fi

# --- Validate Tools -------------------------------------------------------

echo "-------------------------------------------------------"
echo " libsi32 Coverage Report Generator"
echo "-------------------------------------------------------"

if ! si32_sh_require_command_f cmake; then
    exit 1
fi

if ! si32_sh_require_command_f gcc; then
    exit 1
fi

if ! si32_sh_require_command_f gcovr; then
    exit 1
fi

if ! si32_sh_require_command_f ctest; then
    exit 1
fi

if ! si32_sh_require_command_f timeout; then
    exit 1
fi

si32_sh_ensure_directory_f "${ARTIFACTS_DIR}"

echo "  Project root:     ${PROJECT_ROOT}"
echo "  Build directory:  ${BUILD_DIR_PATH}"
echo "  Artifacts dir:    ${ARTIFACTS_DIR}"
echo "  Build jobs:       ${BUILD_JOBS}"
  echo "  Thresholds:       line=${THRESHOLD_LINE}% branch=${THRESHOLD_BRANCH}% func=${THRESHOLD_FUNC}% decision=${THRESHOLD_DECISION}%"
echo "  Suite timeout:    ${SUITE_TIMEOUT}s"
echo ""

# --- Clean (optional) -----------------------------------------------------

if [[ ${CLEAN} -eq 1 ]] && [[ -d "${BUILD_DIR_PATH:?}" ]]; then
    echo "Cleaning ${BUILD_DIR_PATH}..."
    rm -rf "${BUILD_DIR_PATH:?}"
fi

# --- Configure -------------------------------------------------------------

echo "Configuring (Coverage build type + tests)..."
cmake -S "${PROJECT_ROOT}" -B "${BUILD_DIR_PATH}" \
    -DCMAKE_BUILD_TYPE=Coverage \
    -DSI32_BUILD_TESTS=ON \
    -DSI32_BUILD_COVERAGE=ON \
    -DCMAKE_C_COMPILER=gcc \
    2>&1 | tail -5

# --- Build -----------------------------------------------------------------

echo ""
echo "Building library + tests..."
cmake --build "${BUILD_DIR_PATH}" --parallel "${BUILD_JOBS}" 2>&1 | tail -5

# --- Run Tests (with timeout) ---------------------------------------------

echo ""
echo "Running tests (timeout: ${SUITE_TIMEOUT}s)..."
# Delete stale coverage data so parallel-write corruption from previous runs
# cannot inflate counts.  Tests must run sequentially (-j1) because all
# executables share the same library .gcda files; parallel writes corrupt them.
find "${BUILD_DIR_PATH}" -name '*.gcda' -delete 2>/dev/null || true
timeout "${SUITE_TIMEOUT}" ctest --test-dir "${BUILD_DIR_PATH}" \
    --timeout 30 \
    --output-on-failure \
    -j1 ||
    {
        echo "ERROR: Tests failed or timed out"
        exit 1
    }

# --- Generate Coverage Report ----------------------------------------------

echo ""
echo "Generating coverage report..."

REPORT_DIR="${ARTIFACTS_DIR}/coverage"
MCDC_JSON="${REPORT_DIR}/mcdc-coverage.json"
si32_sh_ensure_directory_f "${REPORT_DIR}"

GCOVR_ARGS=(
    --root "${PROJECT_ROOT}"
    --filter "src/"
    --exclude "tests/"
    --txt-metric branch
    --print-summary
    --fail-under-line "${THRESHOLD_LINE}"
    --fail-under-branch "${THRESHOLD_BRANCH}"
    --fail-under-function "${THRESHOLD_FUNC}"
    --fail-under-decision "${THRESHOLD_DECISION}"
    --gcov-ignore-parse-errors=suspicious_hits.warn_once_per_file
    --decisions
    --json "${MCDC_JSON}"
    --json-pretty
)

if [[ ${GENERATE_HTML} -eq 1 ]]; then
    GCOVR_ARGS+=(--html-details "${REPORT_DIR}/index.html")
fi

if [[ ${GENERATE_XML} -eq 1 ]]; then
    GCOVR_ARGS+=(--xml "${REPORT_DIR}/coverage.xml")
fi

gcovr "${GCOVR_ARGS[@]}" 2>&1 | tee "${REPORT_DIR}/summary.txt"
GCOVR_EXIT=$?

echo ""
if [[ ${GCOVR_EXIT} -eq 0 ]]; then
    echo "-------------------------------------------------------"
    echo " [OK] Coverage thresholds MET"
    echo "-------------------------------------------------------"
else
    echo "-------------------------------------------------------"
    echo " [FAIL] Coverage thresholds NOT MET"
    echo "-------------------------------------------------------"
    exit 1
fi

if [[ ${GENERATE_HTML} -eq 1 ]]; then
    echo "  HTML report: ${REPORT_DIR}/index.html"
fi
if [[ ${GENERATE_XML} -eq 1 ]]; then
    echo "  XML report:  ${REPORT_DIR}/coverage.xml"
fi
echo "  JSON report: ${MCDC_JSON}"
echo ""
