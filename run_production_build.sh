#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_production_build.sh [options]

Create production-ready build artifacts in ./artifacts/production containing:
    - GNU-compiled install tree
  - Clang-compiled install tree
    - Build logs

Options:
  -h, --help                Show this help message
  -c, --clean               Remove previous production outputs and production build directories
      --jobs <n>            Parallel jobs passed to build commands (default: half of available CPUs, minimum 1)
      --type <type>         CMake build type (default: Release)
  -g, --generator <name>    CMake generator (e.g. Ninja, Unix Makefiles)

Examples:
  ./run_production_build.sh
  ./run_production_build.sh --clean --jobs 8
  ./run_production_build.sh --generator Ninja
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"
production_dir="${artifacts_dir}/production"
logs_dir="${production_dir}/logs"
source_header_dir="${script_dir}/si32"

do_clean=0
jobs=""
build_type="Release"
generator=""

if [[ ! -f "${shell_lib}" ]]; then
    echo "Error: required shell helper not found: ${shell_lib}" >&2
    exit 1
fi

# shellcheck source=./scripts/lib_sh.sh
. "${shell_lib}"

jobs="$(si32_sh_detect_default_jobs_f)"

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

required_scripts=(
    "${script_dir}/run_build.sh"
)

for script in "${required_scripts[@]}"; do
    if ! si32_sh_require_file_f "${script}" "required script"; then
        exit 1
    fi
done

if [[ "${do_clean}" -eq 1 ]]; then
    echo "[run_production_build.sh] Cleaning previous production artifacts"
    rm -rf -- \
        "${production_dir}" \
        "${script_dir}/build-production-gnu" \
        "${script_dir}/build-production-clang"
fi

si32_sh_ensure_directory_f "${production_dir}"
si32_sh_ensure_directory_f "${logs_dir}"

if ! si32_sh_require_directory_f "${source_header_dir}" "source header directory"; then
    exit 1
fi

source_header_count="$(find "${source_header_dir}" -type f -name '*.h' | wc -l | tr -d '[:space:]')"

if [[ ! "${source_header_count}" =~ ^[1-9][0-9]*$ ]]; then
    echo "Error: failed to determine source header count from ${source_header_dir}" >&2
    exit 1
fi

verify_variant_install_f() {
    local install_prefix="$1"
    local variant_name="$2"
    local installed_public_header
    local installed_header_tree
    local installed_header_count

    installed_public_header="${install_prefix}/include/si32.h"
    installed_header_tree="${install_prefix}/include/si32"

    if [[ ! -f "${installed_public_header}" ]]; then
        echo "Error: [${variant_name}] missing installed public header: ${installed_public_header}" >&2
        return 1
    fi

    if [[ ! -d "${installed_header_tree}" ]]; then
        echo "Error: [${variant_name}] missing installed header directory: ${installed_header_tree}" >&2
        return 1
    fi

    installed_header_count="$(find "${installed_header_tree}" -type f -name '*.h' | wc -l | tr -d '[:space:]')"

    if [[ "${installed_header_count}" != "${source_header_count}" ]]; then
        echo "Error: [${variant_name}] installed header count mismatch." >&2
        echo "       expected: ${source_header_count} (from ./si32)" >&2
        echo "       actual:   ${installed_header_count} (from ${installed_header_tree})" >&2
        return 1
    fi

    if ! find "${install_prefix}" -type f -name 'libsi32.*' | grep -q .; then
        echo "Error: [${variant_name}] no installed library matching libsi32.* found under ${install_prefix}" >&2
        return 1
    fi

    return 0
}

build_variant_f() {
    local compiler="$1"
    local variant_name="$2"
    local build_dir
    local install_prefix
    local -a cmd

    build_dir="${script_dir}/build-production-${compiler}"
    install_prefix="${production_dir}/${variant_name}"

    mkdir -p -- "${install_prefix}"

    cmd=(
        bash "${script_dir}/run_build.sh"
        --compiler "${compiler}"
        --build-dir "${build_dir}"
        --type "${build_type}"
        --tests off
        --install
        --prefix "${install_prefix}"
        --jobs "${jobs}"
    )

    if [[ "${do_clean}" -eq 1 ]]; then
        cmd+=(--clean)
    fi

    if [[ -n "${generator}" ]]; then
        cmd+=(--generator "${generator}")
    fi

    echo "[run_production_build.sh] Building variant: ${variant_name} (${compiler})"
    "${cmd[@]}"

    verify_variant_install_f "${install_prefix}" "${variant_name}"
}

echo "[run_production_build.sh] Repository: ${script_dir}"
echo "[run_production_build.sh] Build type: ${build_type}"
echo "[run_production_build.sh] Jobs: ${jobs}"
if [[ -n "${generator}" ]]; then
    echo "[run_production_build.sh] Generator: ${generator}"
fi

build_variant_f "gnu" "gnu"
build_variant_f "clang" "clang"

for compiler in gnu clang; do
    build_log="${artifacts_dir}/build-${compiler}.log"
    if [[ -f "${build_log}" ]]; then
        cp -f -- "${build_log}" "${logs_dir}/"
    fi
done

if [[ -d "${production_dir}/gcc" ]]; then
    rm -rf -- "${production_dir}/gcc"
fi

manifest_file="${production_dir}/manifest.txt"
{
    echo "libsi32 production build"
    echo "generated_utc: $(si32_sh_now_utc_iso8601_f)"
    echo "build_type: ${build_type}"
    echo "jobs: ${jobs}"
    if [[ -n "${generator}" ]]; then
        echo "generator: ${generator}"
    fi
    echo "gnu_install_prefix: ${production_dir}/gnu"
    echo "clang_install_prefix: ${production_dir}/clang"
    echo "source_header_count: ${source_header_count}"
} >"${manifest_file}"

echo "[run_production_build.sh] Production artifacts created in: ${production_dir}"
echo "[run_production_build.sh] Done"