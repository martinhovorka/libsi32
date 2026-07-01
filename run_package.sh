#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_production_package.sh [options]

Create a release handoff archive from ./artifacts/production.

By default this script regenerates release evidence artifacts from scratch
(clean and consistent), then creates a staged package payload that contains:
- ./artifacts/production
- Additional generated artifacts from ./artifacts (logs, coverage, reports, etc.)
- Intermediate representation artifacts from ./artifacts/ir
- Markdown documentation from ./docs/*.md

The staged payload is then archived into a timestamped file in ./artifacts:
  ./artifacts/libsi32-production-<UTC timestamp>.tar.gz

Options:
-h, --help                  Show this help message
-c, --no-clean              Keep old package archive files instead of removing them
--skip-build                Do not regenerate artifacts; package existing outputs only
--no-strict-artifacts       Skip strict artifact presence validation (enabled by default)
--jobs <n>                  Parallel jobs forwarded to production build script
--type <type>               Build type forwarded to production build script (default: Release)
-g, --generator <name>      CMake generator forwarded to production build script
--output <path>             Output archive path (default: ./artifacts/libsi32-production-<UTC timestamp>.tar.gz)

Examples:
./run_production_package.sh
./run_production_package.sh --no-clean
./run_production_package.sh --skip-build
./run_production_package.sh --strict-artifacts
./run_production_package.sh --output ./artifacts/libsi32-production-release.tar.gz
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"
production_dir="${artifacts_dir}/production"
docs_markdown_dir="${script_dir}/docs"
package_staging_dir="${artifacts_dir}/.production-package-staging"
staged_production_dir="${package_staging_dir}/production"
build_script="${script_dir}/run_production_build.sh"
docs_script="${script_dir}/run_docs.sh"
format_script="${script_dir}/run_format.sh"
coverage_script="${script_dir}/run_coverage.sh"
req_trace_script="${script_dir}/run_req_trace_audit.sh"
cppcheck_script="${script_dir}/run_cppcheck.sh"
tidy_script="${script_dir}/run_tidy.sh"
suppress_script="${script_dir}/run_suppress.sh"
ir_script="${script_dir}/run_intermediate_representation.sh"
coverage_build_dir="${script_dir}/build-coverage"
cppcheck_build_dir="${script_dir}/build-cppcheck"
production_clang_build_dir="${script_dir}/build-production-clang"

do_clean=1
skip_build=0
strict_artifacts=1
jobs=""
build_type="Release"
generator=""
output_arg=""

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

cleanup_package_staging_f() {
    rm -rf -- "${package_staging_dir}"
}

trap cleanup_package_staging_f EXIT

jobs="$(si32_sh_detect_default_jobs_f)"

while (($# > 0)); do
    case "$1" in
    -h | --help)
        usage
        exit 0
        ;;
    -c | --no-clean)
        do_clean=0
        shift
        ;;
    --skip-build)
        skip_build=1
        shift
        ;;
    --no-strict-artifacts)
        strict_artifacts=0
        shift
        ;;
    --jobs)
        jobs="$2"
        shift 2
        ;;
    --type)
        build_type="$2"
        shift 2
        ;;
    -g | --generator)
        generator="$2"
        shift 2
        ;;
    --output)
        output_arg="$2"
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

if ! si32_sh_require_command_f tar; then
    exit 1
fi

verify_required_scripts_f() {
    local required_scripts
    local script_path

    required_scripts=(
        "${build_script}"
        "${docs_script}"
        "${format_script}"
        "${coverage_script}"
        "${req_trace_script}"
        "${cppcheck_script}"
        "${tidy_script}"
        "${suppress_script}"
        "${ir_script}"
    )

    for script_path in "${required_scripts[@]}"; do
        if ! si32_sh_require_file_f "${script_path}" "required script"; then
            return 1
        fi
    done

    return 0
}

run_step_f() {
    local step_name="$1"
    local status
    shift

    echo ""
    echo "-------------------------------------------------------"
    echo "[run_production_package.sh] START: ${step_name}"
    echo "-------------------------------------------------------"

    if "$@"; then
        echo "[run_production_package.sh] PASS: ${step_name}"
        return 0
    else
        status=$?
        echo "[run_production_package.sh] FAIL: ${step_name} (exit code: ${status})" >&2
        return "${status}"
    fi
}

require_clean_git_f() {
    local git_status
    local git_exit

    if ! si32_sh_require_command_f git; then
        echo "Error: git is required to verify a clean working tree before packaging." >&2
        return 1
    fi

    git_status="$(git -C "${script_dir}" status --porcelain 2>&1)"
    git_exit=$?

    if [[ "${git_exit}" -ne 0 ]]; then
        echo "Error: git status failed (exit ${git_exit}): ${git_status}" >&2
        return 1
    fi

    if [[ -n "${git_status}" ]]; then
        echo "Error: git working tree has uncommitted changes." >&2
        echo "       Commit or stash all changes before packaging." >&2
        echo "" >&2
        echo "${git_status}" >&2
        return 1
    fi

    return 0
}

clean_generated_artifacts_f() {
    local artifact_entry
    local artifact_name
    local build_dir

    while IFS= read -r -d '' build_dir; do
        rm -rf -- "${build_dir}"
    done < <(find "${script_dir}" -mindepth 1 -maxdepth 1 -type d -name 'build-*' -print0 | sort -z)

    si32_sh_ensure_directory_f "${artifacts_dir}"
    while IFS= read -r -d '' artifact_entry; do
        artifact_name="$(basename -- "${artifact_entry}")"

        case "${artifact_name}" in
        libsi32-production-*.tar.gz | libsi32-production-*.tar.gz.sha256)
            continue
            ;;
        esac

        rm -rf -- "${artifact_entry}"
    done < <(find "${artifacts_dir}" -mindepth 1 -maxdepth 1 -print0)

    return 0
}

generate_all_artifacts_from_scratch_f() {
    local -a cmd

    run_step_f "Formatting check" \
        bash "${format_script}" --check || return $?

    cmd=(
        bash "${build_script}"
        --clean
        --type "${build_type}"
        --jobs "${jobs}"
    )

    if [[ -n "${generator}" ]]; then
        cmd+=(--generator "${generator}")
    fi

    run_step_f "Production build" "${cmd[@]}" || return $?

    run_step_f "Doxygen documentation" \
        bash "${docs_script}" --clean || return $?

    cmd=(
        bash "${ir_script}"
        --clean
        --jobs "${jobs}"
        --type "${build_type}"
    )

    if [[ -n "${generator}" ]]; then
        cmd+=(--generator "${generator}")
    fi

    run_step_f "Intermediate representation artifacts" "${cmd[@]}" || return $?

    run_step_f "clang-tidy analysis" \
        bash "${tidy_script}" \
        --build-dir "${production_clang_build_dir}" \
        --no-configure \
        --log-file "${artifacts_dir}/clang-tidy.log" || return $?

    run_step_f "Coverage report (100% gate)" \
        bash "${coverage_script}" \
        --threshold-line 100 \
        --threshold-branch 100 \
        --threshold-func 100 \
        --build-dir "${coverage_build_dir}" \
        --clean || return $?

    run_step_f "Unified requirements + traceability audit" \
        bash "${req_trace_script}" \
        --root "${script_dir}" \
        --json-out "${artifacts_dir}/req_traceability_combined_audit.json" \
        --md-out "${artifacts_dir}/req_traceability_combined_audit.md" \
        --coverage-json "${artifacts_dir}/coverage/mcdc-coverage.json" || return $?

    cmd=(
        bash "${cppcheck_script}"
        --build-dir "${cppcheck_build_dir}"
        --type "${build_type}"
        --output "${artifacts_dir}/cppcheck-misra.log"
        --jobs "${jobs}"
    )

    run_step_f "Cppcheck MISRA analysis" "${cmd[@]}" || return $?

    run_step_f "Cppcheck suppression scan" \
        bash "${suppress_script}" \
        --output "${artifacts_dir}/cppcheck-suppress.txt" || return $?

    return 0
}

verify_production_dir_f() {
    local required_dirs
    local required_files
    local item

    required_dirs=(
        "${production_dir}/gnu"
        "${production_dir}/clang"
        "${production_dir}/logs"
    )

    required_files=(
        "${production_dir}/gnu/lib/libsi32.a"
        "${production_dir}/clang/lib/libsi32.a"
        "${production_dir}/gnu/include/si32.h"
        "${production_dir}/clang/include/si32.h"
    )

    for item in "${required_dirs[@]}"; do
        if [[ ! -d "${item}" ]]; then
            echo "Error: required production directory missing: ${item}" >&2
            return 1
        fi
    done

    for item in "${required_files[@]}"; do
        if [[ ! -f "${item}" ]]; then
            echo "Error: required production file missing: ${item}" >&2
            return 1
        fi
    done

    return 0
}

normalize_production_layout_f() {
    if [[ -d "${production_dir}/gcc" ]]; then
        if [[ -d "${production_dir}/gnu" ]]; then
            rm -rf -- "${production_dir}/gcc"
        else
            mv -- "${production_dir}/gcc" "${production_dir}/gnu"
        fi
    fi

    return 0
}

verify_strict_artifacts_f() {
    local required_dirs
    local required_files
    local item
    local missing
    local markdown_doc_count

    missing=0

    required_dirs=(
        "${artifacts_dir}/coverage"
        "${artifacts_dir}/doxygen"
        "${artifacts_dir}/doxygen/html"
        "${artifacts_dir}/doxygen/xml"
        "${artifacts_dir}/doxygen/latex"
        "${artifacts_dir}/ir"
        "${artifacts_dir}/ir/gnu"
        "${artifacts_dir}/ir/clang"
        "${artifacts_dir}/ir/logs"
    )

    required_files=(
        "${artifacts_dir}/coverage/index.html"
        "${artifacts_dir}/coverage/coverage.xml"
        "${artifacts_dir}/coverage/summary.txt"
        "${artifacts_dir}/coverage/mcdc-coverage.json"
        "${artifacts_dir}/doxygen/html/index.html"
        "${artifacts_dir}/doxygen.log"
        "${artifacts_dir}/doxygen_warnings.log"
        "${artifacts_dir}/ir/manifest.txt"
        "${artifacts_dir}/ir/logs/ir-gcc.log"
        "${artifacts_dir}/ir/logs/ir-clang.log"
        "${artifacts_dir}/build-gnu.log"
        "${artifacts_dir}/build-clang.log"
        "${artifacts_dir}/clang-tidy.log"
        "${artifacts_dir}/cppcheck-misra.log"
        "${artifacts_dir}/cppcheck-suppress.txt"
        "${artifacts_dir}/req_traceability_combined_audit.json"
        "${artifacts_dir}/req_traceability_combined_audit.md"
    )

    for item in "${required_dirs[@]}"; do
        if [[ ! -d "${item}" ]]; then
            echo "Error: strict mode missing required artifact directory: ${item}" >&2
            missing=1
        fi
    done

    for item in "${required_files[@]}"; do
        if [[ ! -f "${item}" ]]; then
            echo "Error: strict mode missing required artifact file: ${item}" >&2
            missing=1
        fi
    done

    if [[ -d "${docs_markdown_dir}" ]]; then
        markdown_doc_count="$(find "${docs_markdown_dir}" -mindepth 1 -maxdepth 1 -type f -name '*.md' | wc -l | tr -d '[:space:]')"
    else
        markdown_doc_count="0"
    fi

    if [[ "${markdown_doc_count}" == "0" ]]; then
        echo "Error: strict mode missing markdown docs: ${docs_markdown_dir}/*.md" >&2
        missing=1
    fi

    if [[ "${missing}" -ne 0 ]]; then
        echo "Error: strict artifact validation failed." >&2
        echo "       Re-run without --skip-build to regenerate all artifacts from scratch, or run without --strict-artifacts." >&2
        return 1
    fi

    return 0
}

stage_package_payload_f() {
    local docs_md_file

    rm -rf -- "${package_staging_dir}"
    mkdir -p -- "${package_staging_dir}"

    cp -a -- "${production_dir}" "${staged_production_dir}"

    rm -f -- "${staged_production_dir}/manifest.txt"
    rm -rf -- "${staged_production_dir}/artifacts"

    if [[ -d "${staged_production_dir}/gcc" ]]; then
        rm -rf -- "${staged_production_dir}/gnu"
        mv -- "${staged_production_dir}/gcc" "${staged_production_dir}/gnu"
    fi

    rm -rf -- "${staged_production_dir}/logs"
    mkdir -p -- "${staged_production_dir}/logs"

    cp -f -- "${artifacts_dir}/build-clang.log" "${staged_production_dir}/logs/build-clang.log"
    cp -f -- "${artifacts_dir}/build-gnu.log" "${staged_production_dir}/logs/build-gnu.log"
    cp -f -- "${artifacts_dir}/clang-tidy.log" "${staged_production_dir}/logs/clang-tidy.log"
    cp -f -- "${artifacts_dir}/cppcheck-misra.log" "${staged_production_dir}/logs/cppcheck-misra.log"
    cp -f -- "${artifacts_dir}/cppcheck-suppress.txt" "${staged_production_dir}/logs/cppcheck-suppress.txt"
    cp -f -- "${artifacts_dir}/doxygen.log" "${staged_production_dir}/logs/doxygen.log"
    cp -f -- "${artifacts_dir}/doxygen_warnings.log" "${staged_production_dir}/logs/doxygen_warnings.log"
    cp -f -- "${artifacts_dir}/req_traceability_combined_audit.json" "${staged_production_dir}/logs/req_traceability_combined_audit.json"
    cp -f -- "${artifacts_dir}/req_traceability_combined_audit.md" "${staged_production_dir}/logs/req_traceability_combined_audit.md"
    cp -f -- "${artifacts_dir}/ir/logs/ir-clang.log" "${staged_production_dir}/logs/ir-clang.log"
    cp -f -- "${artifacts_dir}/ir/logs/ir-gcc.log" "${staged_production_dir}/logs/ir-gnu.log"
    cp -f -- "${artifacts_dir}/ir/manifest.txt" "${staged_production_dir}/logs/ir-manifest.txt"

    rm -rf -- "${staged_production_dir}/coverage" "${staged_production_dir}/doxygen" "${staged_production_dir}/clang-ir" "${staged_production_dir}/gnu-ir"
    cp -a -- "${artifacts_dir}/coverage" "${staged_production_dir}/coverage"
    cp -a -- "${artifacts_dir}/doxygen" "${staged_production_dir}/doxygen"
    cp -a -- "${artifacts_dir}/ir/clang" "${staged_production_dir}/clang-ir"
    cp -a -- "${artifacts_dir}/ir/gnu" "${staged_production_dir}/gnu-ir"

    rm -rf -- "${staged_production_dir}/docs"
    mkdir -p -- "${staged_production_dir}/docs"
    if [[ -d "${docs_markdown_dir}" ]]; then
        while IFS= read -r -d '' docs_md_file; do
            cp -a -- "${docs_md_file}" "${staged_production_dir}/docs/"
        done < <(find "${docs_markdown_dir}" -mindepth 1 -maxdepth 1 -type f -name '*.md' -print0 | sort -z)
    fi

    cat >"${staged_production_dir}/README.md" <<'EOF'
libsi32 production package

Directory structure:
- ./gnu/        GNU-built install tree (headers, libraries, CMake config)
- ./clang/      Clang-built install tree (headers, libraries, CMake config)
- ./logs/       Build and QA logs, audit reports, and IR logs
- ./coverage/   Coverage reports (HTML, XML, summary, mcdc-coverage.json)
- ./doxygen/    Generated Doxygen artifacts (HTML, XML, LaTeX)
- ./clang-ir/   Clang/LLVM intermediate representation artifacts
- ./gnu-ir/     GNU intermediate representation artifacts
- ./docs/       Markdown documentation files copied directly from ./docs/*.md

Notes:
- This package intentionally excludes manifest.txt.
- The ./docs directory contains markdown files only (no generated Doxygen content).
EOF
}

if [[ "${skip_build}" -eq 0 ]]; then
    echo "[run_production_package.sh] Cleaning generated artifacts and build directories"
    clean_generated_artifacts_f
fi

echo "[run_production_package.sh] Verifying clean git working tree"
if ! require_clean_git_f; then
    exit 1
fi

if [[ "${skip_build}" -eq 0 ]]; then
    if ! verify_required_scripts_f; then
        exit 1
    fi

    echo "[run_production_package.sh] Regenerating artifact set from scratch"
    generate_all_artifacts_from_scratch_f
else
    echo "[run_production_package.sh] Skipping artifact regeneration (--skip-build)"
fi

normalize_production_layout_f

if ! verify_production_dir_f; then
    exit 1
fi

if [[ "${strict_artifacts}" -eq 1 ]]; then
    echo "[run_production_package.sh] Validating strict artifact requirements"
    if ! verify_strict_artifacts_f; then
        exit 1
    fi
fi

if [[ -n "${output_arg}" ]]; then
    case "${output_arg}" in
    /*)
        output_file="${output_arg}"
        ;;
    *)
        output_file="${script_dir}/${output_arg}"
        ;;
    esac
else
    timestamp="$(si32_sh_now_utc_iso8601_f | tr -d '-' | tr -d ':')"
    output_file="${artifacts_dir}/libsi32-production-${timestamp}.tar.gz"
fi

output_dir="$(dirname -- "${output_file}")"
si32_sh_ensure_directory_f "${output_dir}"

if [[ "${do_clean}" -eq 1 ]]; then
    rm -f -- "${artifacts_dir}"/libsi32-production-*.tar.gz "${artifacts_dir}"/libsi32-production-*.tar.gz.sha256
    rm -f -- "${output_file}" "${output_file}.sha256"
fi

echo "[run_production_package.sh] Staging package payload"
stage_package_payload_f

echo "[run_production_package.sh] Creating archive: ${output_file}"
tar -czf "${output_file}" -C "${package_staging_dir}" production

if command -v sha256sum >/dev/null 2>&1; then
    sha256sum "${output_file}" >"${output_file}.sha256"
    echo "[run_production_package.sh] Checksum file: ${output_file}.sha256"
else
    echo "[run_production_package.sh] sha256sum not found; skipping checksum generation"
fi

archive_size_bytes="$(wc -c <"${output_file}" | tr -d '[:space:]')"

echo "[run_production_package.sh] Archive size (bytes): ${archive_size_bytes}"
echo "[run_production_package.sh] Done"