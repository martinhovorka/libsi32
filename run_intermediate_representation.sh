#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: ./run_intermediate_representation.sh [options]

Generate intermediate representation artifacts for both GCC and Clang/LLVM.
Outputs are written under ./artifacts/ir.
Logs are written under ./artifacts/ir/logs.

Options:
  -h, --help                Show this help message
  -c, --clean               Remove previous IR artifacts and IR build directories before running
      --jobs <n>            Parallel jobs forwarded to build preparation (default: half of available CPUs, minimum 1)
      --type <type>         CMake build type forwarded to build preparation (default: Release)
  -g, --generator <name>    CMake generator forwarded to build preparation

Examples:
  ./run_intermediate_representation.sh
  ./run_intermediate_representation.sh --clean
  ./run_intermediate_representation.sh --jobs 8 --type Debug
  ./run_intermediate_representation.sh --generator Ninja
EOF
}

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
shell_lib="${script_dir}/scripts/lib_sh.sh"
artifacts_dir="${script_dir}/artifacts"
ir_root_dir="${artifacts_dir}/ir"
gnu_ir_dir="${ir_root_dir}/gnu"
clang_ir_dir="${ir_root_dir}/clang"
ir_logs_dir="${ir_root_dir}/logs"
log_gcc="${ir_logs_dir}/ir-gcc.log"
log_clang="${ir_logs_dir}/ir-clang.log"
manifest_file="${ir_root_dir}/manifest.txt"
build_dir_gnu="${script_dir}/build-ir-gnu"
build_dir_clang="${script_dir}/build-ir-clang"
clang_counts_file="${ir_root_dir}/.counts-clang"
gcc_counts_file="${ir_root_dir}/.counts-gcc"

jobs=""
build_type="Release"
generator=""
do_clean=0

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

if ! si32_sh_require_command_f python3; then
    exit 1
fi

if ! si32_sh_require_file_f "${script_dir}/run_build.sh" "required script"; then
    exit 1
fi

if ! si32_sh_require_directory_f "${script_dir}/src" "source directory"; then
    exit 1
fi

if [[ "${do_clean}" -eq 1 ]]; then
    echo "[run_intermediate_representation.sh] Cleaning previous IR artifacts"
    rm -rf -- "${ir_root_dir}" "${build_dir_gnu}" "${build_dir_clang}"
fi

si32_sh_ensure_directory_f "${ir_root_dir}"
si32_sh_ensure_directory_f "${gnu_ir_dir}"
si32_sh_ensure_directory_f "${clang_ir_dir}"
si32_sh_ensure_directory_f "${ir_logs_dir}"
: >"${log_gcc}"
: >"${log_clang}"

{
    echo "[run_intermediate_representation.sh] Started: $(si32_sh_now_utc_iso8601_f)"
    echo "[run_intermediate_representation.sh] Compiler flow: gnu"
    echo "[run_intermediate_representation.sh] Build dir: ${build_dir_gnu}"
    echo "[run_intermediate_representation.sh] Artifact dir: ${gnu_ir_dir}"
} >>"${log_gcc}"

{
    echo "[run_intermediate_representation.sh] Started: $(si32_sh_now_utc_iso8601_f)"
    echo "[run_intermediate_representation.sh] Compiler flow: clang"
    echo "[run_intermediate_representation.sh] Build dir: ${build_dir_clang}"
    echo "[run_intermediate_representation.sh] Artifact dir: ${clang_ir_dir}"
} >>"${log_clang}"

run_build_prep_f() {
    local compiler="$1"
    local build_dir="$2"
    local -a cmd

    cmd=(
        bash "${script_dir}/run_build.sh"
        --compiler "${compiler}"
        --build-dir "${build_dir}"
        --type "${build_type}"
        --tests off
        --jobs "${jobs}"
    )

    if [[ "${do_clean}" -eq 1 ]]; then
        cmd+=(--clean)
    fi

    if [[ -n "${generator}" ]]; then
        cmd+=(--generator "${generator}")
    fi

    echo "[run_intermediate_representation.sh] Preparing build context (${compiler})"
    "${cmd[@]}"
}

emit_ir_from_compile_db_f() {
    local mode="$1"
    local compile_db="$2"
    local source_root="$3"
    local output_dir="$4"
    local log_file="$5"
    local counts_file="$6"

    python3 - "${mode}" "${compile_db}" "${source_root}" "${output_dir}" "${log_file}" "${counts_file}" <<'PY'
import json
import os
import shlex
import subprocess
import sys
from pathlib import Path

mode = sys.argv[1]
compile_db_path = Path(sys.argv[2]).resolve()
source_root = Path(sys.argv[3]).resolve()
output_dir = Path(sys.argv[4]).resolve()
log_path = Path(sys.argv[5]).resolve()
counts_path = Path(sys.argv[6]).resolve()


def write_log(message: str) -> None:
    with log_path.open("a", encoding="utf-8") as log_handle:
        log_handle.write(message)


def parse_arguments(entry: dict, compile_db_parent: Path) -> tuple[list[str], Path, Path]:
    raw_arguments = entry.get("arguments")
    raw_command = entry.get("command")

    if isinstance(raw_arguments, list):
        args = [str(value) for value in raw_arguments]
    elif isinstance(raw_command, str):
        args = shlex.split(raw_command)
    else:
        raise RuntimeError("compile_commands entry missing both 'arguments' and 'command'")

    if len(args) == 0:
        raise RuntimeError("compile_commands entry contains empty command")

    directory_value = entry.get("directory")
    if isinstance(directory_value, str) and len(directory_value) > 0:
        directory = Path(directory_value)
    else:
        directory = compile_db_parent

    if not directory.is_absolute():
        directory = (compile_db_parent / directory).resolve()
    else:
        directory = directory.resolve()

    file_value = entry.get("file")
    if not isinstance(file_value, str) or len(file_value) == 0:
        raise RuntimeError("compile_commands entry missing 'file' path")

    source_path = Path(file_value)
    if not source_path.is_absolute():
        source_path = (directory / source_path).resolve()
    else:
        source_path = source_path.resolve()

    return args, directory, source_path


def build_base_command(args: list[str], directory: Path, source_path: Path) -> tuple[str, list[str]]:
    compiler = args[0]
    filtered: list[str] = []

    i = 1
    while i < len(args):
        arg = args[i]

        if arg == "-c":
            i += 1
            continue

        if arg == "-o":
            i += 2
            continue

        if arg.startswith("-o") and len(arg) > 2:
            i += 1
            continue

        if arg in {"-MD", "-MMD", "-MP", "-MG", "-MM", "-M", "-E"}:
            i += 1
            continue

        if arg in {"-MF", "-MT", "-MQ", "-MJ"}:
            i += 2
            continue

        if arg.endswith(".c"):
            candidate = Path(arg)
            if not candidate.is_absolute():
                candidate = (directory / candidate).resolve()
            else:
                candidate = candidate.resolve()

            if candidate == source_path:
                i += 1
                continue

        filtered.append(arg)
        i += 1

    return compiler, filtered


def collect_entries(entries: list[dict], src_root: Path, compile_db_parent: Path) -> list[tuple[dict, Path, Path]]:
    selected: dict[str, tuple[dict, Path, Path]] = {}

    for entry in entries:
        if not isinstance(entry, dict):
            continue

        try:
            _, directory, source_path = parse_arguments(entry, compile_db_parent)
        except RuntimeError:
            continue

        if source_path.suffix != ".c":
            continue

        try:
            source_path.relative_to(src_root)
        except ValueError:
            continue

        selected[str(source_path)] = (entry, directory, source_path)

    return [selected[key] for key in sorted(selected.keys())]


def run_command(command: list[str], cwd: Path, prefix: str) -> None:
    write_log(f"[{mode}] {prefix}: {shlex.join(command)}\n")
    completed = subprocess.run(
        command,
        cwd=str(cwd),
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        check=False,
    )

    if completed.stdout:
        write_log(completed.stdout)
        if not completed.stdout.endswith("\n"):
            write_log("\n")

    write_log(f"[{mode}] exit={completed.returncode}\n")

    if completed.returncode != 0:
        raise RuntimeError(f"IR command failed ({prefix}) for cwd={cwd}")


def ensure_parent(path: Path) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)


output_dir.mkdir(parents=True, exist_ok=True)
counts_path.parent.mkdir(parents=True, exist_ok=True)

with compile_db_path.open("r", encoding="utf-8") as handle:
    loaded_entries = json.load(handle)

if not isinstance(loaded_entries, list):
    raise RuntimeError(f"Invalid compile_commands.json format: {compile_db_path}")

compile_db_parent = compile_db_path.parent
selected_entries = collect_entries(loaded_entries, source_root, compile_db_parent)

counts: dict[str, int] = {
    "sources_total": len(selected_entries),
    "sources_processed": 0,
}

if mode == "clang":
    counts["ll_files"] = 0
    counts["bc_files"] = 0
elif mode == "gcc":
    counts["asm_files"] = 0
    counts["gimple_files"] = 0
    counts["rtl_expand_files"] = 0
else:
    raise RuntimeError(f"Unsupported mode: {mode}")

if len(selected_entries) == 0:
    write_log(f"[{mode}] No source entries found under {source_root}\n")

for entry, directory, source_path in selected_entries:
    args, _, _ = parse_arguments(entry, compile_db_parent)
    compiler, base_args = build_base_command(args, directory, source_path)

    relative_stem = source_path.relative_to(source_root).with_suffix("")
    destination_dir = output_dir / relative_stem.parent
    destination_dir.mkdir(parents=True, exist_ok=True)

    stem = relative_stem.name

    if mode == "clang":
        ll_path = destination_dir / f"{stem}.ll"
        bc_path = destination_dir / f"{stem}.bc"
        ensure_parent(ll_path)
        ensure_parent(bc_path)

        command_ll = [compiler, *base_args, "-S", "-emit-llvm", "-o", str(ll_path), str(source_path)]
        command_bc = [compiler, *base_args, "-emit-llvm", "-c", "-o", str(bc_path), str(source_path)]

        run_command(command_ll, directory, f"clang-ll:{source_path}")
        run_command(command_bc, directory, f"clang-bc:{source_path}")

        counts["ll_files"] += 1
        counts["bc_files"] += 1

    elif mode == "gcc":
        asm_path = destination_dir / f"{stem}.s"
        gimple_path = destination_dir / f"{stem}.gimple"
        rtl_path = destination_dir / f"{stem}.rtl_expand"
        ensure_parent(asm_path)
        ensure_parent(gimple_path)
        ensure_parent(rtl_path)

        command_gcc = [
            compiler,
            *base_args,
            "-S",
            "-o",
            str(asm_path),
            f"-fdump-tree-gimple={gimple_path}",
            f"-fdump-rtl-expand={rtl_path}",
            str(source_path),
        ]

        run_command(command_gcc, directory, f"gcc-ir:{source_path}")

        counts["asm_files"] += 1
        counts["gimple_files"] += 1
        counts["rtl_expand_files"] += 1

    counts["sources_processed"] += 1

with counts_path.open("w", encoding="utf-8") as counts_handle:
    for key in sorted(counts.keys()):
        counts_handle.write(f"{key}={counts[key]}\n")

print(f"{mode}: processed {counts['sources_processed']} sources")
PY
}

read_count_value_f() {
    local counts_file="$1"
    local key="$2"
    local value

    value="$(grep -E "^${key}=" "${counts_file}" | head -n 1 | cut -d'=' -f2- || true)"
    if [[ -z "${value}" ]]; then
        value="0"
    fi

    printf '%s\n' "${value}"
}

echo "[run_intermediate_representation.sh] Repository: ${script_dir}"
echo "[run_intermediate_representation.sh] Build type: ${build_type}"
echo "[run_intermediate_representation.sh] Jobs: ${jobs}"
if [[ -n "${generator}" ]]; then
    echo "[run_intermediate_representation.sh] Generator: ${generator}"
fi

run_build_prep_f "gnu" "${build_dir_gnu}"
run_build_prep_f "clang" "${build_dir_clang}"

compile_db_gnu="${build_dir_gnu}/compile_commands.json"
compile_db_clang="${build_dir_clang}/compile_commands.json"

if ! si32_sh_require_file_f "${compile_db_gnu}" "compile database"; then
    exit 1
fi

if ! si32_sh_require_file_f "${compile_db_clang}" "compile database"; then
    exit 1
fi

source_count="$(find "${script_dir}/src" -type f -name '*.c' | wc -l | tr -d '[:space:]')"

echo "[run_intermediate_representation.sh] Source files discovered: ${source_count}"

echo "[run_intermediate_representation.sh] Generating Clang/LLVM IR"
emit_ir_from_compile_db_f "clang" "${compile_db_clang}" "${script_dir}/src" "${clang_ir_dir}" "${log_clang}" "${clang_counts_file}"

echo "[run_intermediate_representation.sh] Generating GCC IR"
emit_ir_from_compile_db_f "gcc" "${compile_db_gnu}" "${script_dir}/src" "${gnu_ir_dir}" "${log_gcc}" "${gcc_counts_file}"

clang_sources_processed="$(read_count_value_f "${clang_counts_file}" "sources_processed")"
clang_ll_count="$(read_count_value_f "${clang_counts_file}" "ll_files")"
clang_bc_count="$(read_count_value_f "${clang_counts_file}" "bc_files")"

gcc_sources_processed="$(read_count_value_f "${gcc_counts_file}" "sources_processed")"
gcc_asm_count="$(read_count_value_f "${gcc_counts_file}" "asm_files")"
gcc_gimple_count="$(read_count_value_f "${gcc_counts_file}" "gimple_files")"
gcc_rtl_count="$(read_count_value_f "${gcc_counts_file}" "rtl_expand_files")"

{
    echo "libsi32 intermediate representation build"
    echo "generated_utc: $(si32_sh_now_utc_iso8601_f)"
    echo "build_type: ${build_type}"
    echo "jobs: ${jobs}"
    if [[ -n "${generator}" ]]; then
        echo "generator: ${generator}"
    fi
    echo "source_root: ${script_dir}/src"
    echo "source_count: ${source_count}"
    echo "gcc_build_dir: ${build_dir_gnu}"
    echo "clang_build_dir: ${build_dir_clang}"
    echo "gcc_artifact_dir: ${gnu_ir_dir}"
    echo "clang_artifact_dir: ${clang_ir_dir}"
    echo "gcc_sources_processed: ${gcc_sources_processed}"
    echo "gcc_asm_files: ${gcc_asm_count}"
    echo "gcc_gimple_files: ${gcc_gimple_count}"
    echo "gcc_rtl_expand_files: ${gcc_rtl_count}"
    echo "clang_sources_processed: ${clang_sources_processed}"
    echo "clang_ll_files: ${clang_ll_count}"
    echo "clang_bc_files: ${clang_bc_count}"
    echo "gcc_log: ${log_gcc}"
    echo "clang_log: ${log_clang}"
} >"${manifest_file}"

rm -f -- "${clang_counts_file}" "${gcc_counts_file}"

echo "[run_intermediate_representation.sh] Clang sources processed: ${clang_sources_processed}"
echo "[run_intermediate_representation.sh] Clang outputs: ll=${clang_ll_count}, bc=${clang_bc_count}"
echo "[run_intermediate_representation.sh] GCC sources processed: ${gcc_sources_processed}"
echo "[run_intermediate_representation.sh] GCC outputs: asm=${gcc_asm_count}, gimple=${gcc_gimple_count}, rtl_expand=${gcc_rtl_count}"
echo "[run_intermediate_representation.sh] Manifest: ${manifest_file}"
echo "[run_intermediate_representation.sh] Done"