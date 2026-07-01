#!/usr/bin/env bash

# Shared shell helpers for repository scripts.

si32_sh_detect_default_jobs_f() {
    local cpus

    cpus="$(getconf _NPROCESSORS_ONLN 2>/dev/null || true)"
    if [[ ! "${cpus}" =~ ^[1-9][0-9]*$ ]]; then
        cpus="$(nproc 2>/dev/null || true)"
    fi
    if [[ ! "${cpus}" =~ ^[1-9][0-9]*$ ]]; then
        cpus=1
    fi

    cpus=$((cpus / 2))
    if [[ "${cpus}" -lt 1 ]]; then
        cpus=1
    fi

    printf '%s\n' "${cpus}"
}

si32_sh_require_command_f() {
    local cmd

    cmd="${1:-}"
    if [[ -z "${cmd}" ]]; then
        echo "Error: si32_sh_require_command_f requires a command name." >&2
        return 2
    fi

    if ! command -v "${cmd}" >/dev/null 2>&1; then
        echo "Error: ${cmd} is not installed or not in PATH." >&2
        return 1
    fi

    return 0
}

si32_sh_validate_positive_int_f() {
    local value
    local name

    value="${1:-}"
    name="${2:-value}"

    if [[ -z "${value}" ]]; then
        echo "Error: ${name} requires a value." >&2
        return 2
    fi

    if [[ ! "${value}" =~ ^[1-9][0-9]*$ ]]; then
        echo "Error: ${name} must be a positive integer." >&2
        return 1
    fi

    return 0
}

si32_sh_validate_non_negative_int_f() {
    local value
    local name

    value="${1:-}"
    name="${2:-value}"

    if [[ -z "${value}" ]]; then
        echo "Error: ${name} requires a value." >&2
        return 2
    fi

    if [[ ! "${value}" =~ ^[0-9]+$ ]]; then
        echo "Error: ${name} must be a non-negative integer." >&2
        return 1
    fi

    return 0
}

si32_sh_require_file_f() {
    local path
    local description

    path="${1:-}"
    description="${2:-required file}"

    if [[ -z "${path}" ]]; then
        echo "Error: si32_sh_require_file_f requires a path." >&2
        return 2
    fi

    if [[ ! -f "${path}" ]]; then
        echo "Error: ${description} not found: ${path}" >&2
        return 1
    fi

    return 0
}

si32_sh_require_directory_f() {
    local path
    local description

    path="${1:-}"
    description="${2:-required directory}"

    if [[ -z "${path}" ]]; then
        echo "Error: si32_sh_require_directory_f requires a path." >&2
        return 2
    fi

    if [[ ! -d "${path}" ]]; then
        echo "Error: ${description} not found: ${path}" >&2
        return 1
    fi

    return 0
}

si32_sh_ensure_directory_f() {
    local path

    path="${1:-}"
    if [[ -z "${path}" ]]; then
        echo "Error: si32_sh_ensure_directory_f requires a path." >&2
        return 2
    fi

    mkdir -p -- "${path}"
}

si32_sh_ensure_parent_dir_f() {
    local path
    local parent_dir

    path="${1:-}"
    if [[ -z "${path}" ]]; then
        echo "Error: si32_sh_ensure_parent_dir_f requires a path." >&2
        return 2
    fi

    parent_dir="$(dirname -- "${path}")"
    mkdir -p -- "${parent_dir}"
}

si32_sh_now_utc_iso8601_f() {
    date -u '+%Y-%m-%dT%H:%M:%SZ'
}
