#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_docs.sh [options]

Generate API documentation using Doxygen configuration from Doxyfile.

Options:
  -h, --help                Show this help message
  -c, --clean               Remove previous generated docs and logs before run
      --doxyfile <path>     Path to Doxygen config file (default: ./Doxyfile)
      --log-file <path>     Path to Doxygen console log (default: ./artifacts/doxygen.log)

Examples:
  ./run_docs.sh
  ./run_docs.sh --clean
  ./run_docs.sh --doxyfile ./Doxyfile --log-file ./artifacts/doxygen.log
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"
output_dir="${script_dir}/artifacts/doxygen"
legacy_output_dir="${script_dir}/docs/doxygen_output"
doxyfile="${script_dir}/Doxyfile"
log_file="${artifacts_dir}/doxygen.log"
warnings_log="${artifacts_dir}/doxygen_warnings.log"
do_clean=0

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
    -c | --clean)
        do_clean=1
        shift
        ;;
    --doxyfile)
        doxyfile="$2"
        shift 2
        ;;
    --log-file)
        log_file="$2"
        shift 2
        ;;
    *)
        echo "Unknown option: $1" >&2
        usage
        exit 1
        ;;
    esac
done

if ! si32_sh_require_file_f "${doxyfile}" "Doxygen config"; then
    exit 1
fi

if ! si32_sh_require_command_f doxygen; then
    exit 1
fi

if ! si32_sh_require_command_f dot; then
    echo "       This project requires dot because Doxyfile sets HAVE_DOT=YES." >&2
    exit 1
fi

si32_sh_ensure_directory_f "${artifacts_dir}"
si32_sh_ensure_parent_dir_f "${log_file}"

if [[ "${do_clean}" -eq 1 ]]; then
    echo "[run_docs.sh] Cleaning previous outputs"
    rm -rf -- "${output_dir}" "${legacy_output_dir}" "${log_file}" "${warnings_log}"
fi

echo "[run_docs.sh] Repository: ${script_dir}"
echo "[run_docs.sh] Doxyfile:   ${doxyfile}"
echo "[run_docs.sh] Log file:   ${log_file}"
echo "[run_docs.sh] Warnings:   ${warnings_log}"
echo "[run_docs.sh] Doxygen:    $(doxygen --version)"
echo "[run_docs.sh] Graphviz:   $(dot -V 2>&1)"

if doxygen "${doxyfile}" >"${log_file}" 2>&1; then
    echo "[run_docs.sh] Doxygen completed successfully"
else
    status=$?
    echo "[run_docs.sh] Doxygen failed (exit code: ${status})" >&2
    echo "[run_docs.sh] Last 60 log lines:" >&2
    tail -n 60 -- "${log_file}" >&2 || true
    exit "${status}"
fi

if [[ ! -d "${output_dir}/html" ]]; then
    echo "Error: expected HTML output directory is missing: ${output_dir}/html" >&2
    exit 1
fi
if [[ ! -d "${output_dir}/xml" ]]; then
    echo "Error: expected XML output directory is missing: ${output_dir}/xml" >&2
    exit 1
fi
if [[ ! -d "${output_dir}/latex" ]]; then
    echo "Error: expected LaTeX output directory is missing: ${output_dir}/latex" >&2
    exit 1
fi

if [[ -f "${warnings_log}" ]]; then
    warning_lines="$(wc -l <"${warnings_log}")"
else
    warning_lines=0
fi

html_file_count="$(find "${output_dir}/html" -type f | wc -l)"
svg_file_count="$(find "${output_dir}/html" -type f -name '*.svg' | wc -l)"
xml_file_count="$(find "${output_dir}/xml" -type f | wc -l)"
latex_file_count="$(find "${output_dir}/latex" -type f | wc -l)"

echo "[run_docs.sh] Output summary"
echo "[run_docs.sh]   HTML files:  ${html_file_count}"
echo "[run_docs.sh]   HTML SVG:    ${svg_file_count}"
echo "[run_docs.sh]   XML files:   ${xml_file_count}"
echo "[run_docs.sh]   LaTeX files: ${latex_file_count}"
echo "[run_docs.sh]   Warnings:    ${warning_lines}"

echo "[run_docs.sh] Done"
