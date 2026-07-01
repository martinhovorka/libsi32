#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_build.sh [options]

Options:
      --compiler <name>     Compiler to use: gnu|clang (REQUIRED)
  -h, --help                Show this help message
  -c, --clean               Remove build directory before configuring
  -b, --build-dir <dir>     Build directory (default: ./build)
  -t, --type <type>         CMake build type (default: Release)
  -g, --generator <name>    CMake generator (e.g. Ninja, Unix Makefiles)
      --jobs <n>            Parallel build jobs passed to CMake build (default: half of available CPUs, minimum 1)
      --target <name>       Build target (repeatable)
      --tests <mode>        Test mode: auto|on|off (default: auto)
      --run-tests           Run ctest after build (only when tests are enabled)
      --install             Run 'cmake --install' after build
      --prefix <path>       CMAKE_INSTALL_PREFIX value
      --cmake-arg <arg>     Extra argument passed to configure command (repeatable)
      --build-arg <arg>     Extra argument passed after '--' to build tool (repeatable)

Examples:
    ./run_build.sh --compiler gnu
    ./run_build.sh --compiler clang --clean --type Debug --jobs 8
    ./run_build.sh --compiler gnu --generator Ninja --tests on --run-tests
    ./run_build.sh --compiler clang --install --prefix /usr/local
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

build_dir="${script_dir}/build"
build_type="Release"
generator=""
compiler=""
tests_mode="auto"
run_tests=0
do_install=0
do_clean=0
install_prefix=""
jobs="$(si32_sh_detect_default_jobs_f)"

declare -a targets=()
declare -a cmake_args=()
declare -a build_args=()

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
    --compiler)
        compiler="$2"
        shift 2
        ;;
    -b | --build-dir)
        build_dir="$2"
        shift 2
        ;;
    -t | --type)
        build_type="$2"
        shift 2
        ;;
    -g | --generator)
        generator="$2"
        shift 2
        ;;
    --jobs)
        jobs="$2"
        shift 2
        ;;
    --target)
        targets+=("$2")
        shift 2
        ;;
    --tests)
        tests_mode="$2"
        shift 2
        ;;
    --run-tests)
        run_tests=1
        shift
        ;;
    --install)
        do_install=1
        shift
        ;;
    --prefix)
        install_prefix="$2"
        shift 2
        ;;
    --cmake-arg)
        cmake_args+=("$2")
        shift 2
        ;;
    --build-arg)
        build_args+=("$2")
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

# --compiler is mandatory
case "${compiler}" in
gnu)
    c_compiler="gcc"
    ;;
clang)
    c_compiler="clang"
    ;;
"")
    echo "Error: --compiler is required (gnu|clang)" >&2
    usage
    exit 1
    ;;
*)
    echo "Error: invalid value for --compiler: ${compiler} (expected gnu|clang)" >&2
    exit 1
    ;;
esac

if ! si32_sh_require_command_f cmake; then
    exit 1
fi

if ! si32_sh_require_command_f "${c_compiler}"; then
    exit 1
fi

si32_sh_ensure_directory_f "${artifacts_dir}"
log_file="${artifacts_dir}/build-${compiler}.log"

# Mirror all output to stdout/stderr and compiler-specific log (overwritten each run).
exec > >(tee "${log_file}") 2>&1

case "${tests_mode}" in
auto)
    if [[ -d "${script_dir}/tests" ]]; then
        tests_enabled="ON"
    else
        tests_enabled="OFF"
    fi
    ;;
on)
    if [[ ! -d "${script_dir}/tests" ]]; then
        echo "Error: --tests on requested, but '${script_dir}/tests' does not exist." >&2
        exit 1
    fi
    tests_enabled="ON"
    ;;
off)
    tests_enabled="OFF"
    ;;
*)
    echo "Invalid value for --tests: ${tests_mode} (expected auto|on|off)" >&2
    exit 1
    ;;
esac

if [[ "${do_clean}" -eq 1 ]]; then
    echo "[run_build.sh] Cleaning ${build_dir}"
    rm -rf -- "${build_dir}"
fi

si32_sh_ensure_directory_f "${build_dir}"

configure_cmd=(
    cmake
    -S "${script_dir}"
    -B "${build_dir}"
    -DCMAKE_C_COMPILER="${c_compiler}"
    -DCMAKE_BUILD_TYPE="${build_type}"
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
    -DSI32_BUILD_TESTS="${tests_enabled}"
)

if [[ -n "${generator}" ]]; then
    configure_cmd+=(-G "${generator}")
fi

if [[ -n "${install_prefix}" ]]; then
    configure_cmd+=(-DCMAKE_INSTALL_PREFIX="${install_prefix}")
fi

if ((${#cmake_args[@]} > 0)); then
    configure_cmd+=("${cmake_args[@]}")
fi

echo "[run_build.sh] Configuring (compiler=${compiler}, ${build_type}, tests=${tests_enabled})"
"${configure_cmd[@]}"

build_cmd=(cmake --build "${build_dir}")

if [[ -n "${jobs}" ]]; then
    build_cmd+=(--parallel "${jobs}")
fi

if ((${#targets[@]} > 0)); then
    build_cmd+=(--target "${targets[@]}")
fi

if ((${#build_args[@]} > 0)); then
    build_cmd+=(-- "${build_args[@]}")
fi

echo "[run_build.sh] Building"
"${build_cmd[@]}"

if [[ "${run_tests}" -eq 1 ]]; then
    if [[ "${tests_enabled}" == "ON" ]]; then
        if ! si32_sh_require_command_f ctest; then
            exit 1
        fi

        echo "[run_build.sh] Running tests"
        ctest --test-dir "${build_dir}" --output-on-failure
    else
        echo "[run_build.sh] Skipping tests because tests are disabled"
    fi
fi

if [[ "${do_install}" -eq 1 ]]; then
    echo "[run_build.sh] Installing"
    cmake --install "${build_dir}"
fi

echo "[run_build.sh] Done"
