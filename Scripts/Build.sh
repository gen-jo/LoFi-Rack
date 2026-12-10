#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
OUT_DIR="${ROOT_DIR}/Out"
PRODUCT_CONFIG="${ROOT_DIR}/product_config.json"
BA_BUILD_SCRIPT="${ROOT_DIR}/Submodules/BA_PluginScripts/Build.sh"
BA_SUBMODULE_PATH="${ROOT_DIR}/Submodules/BA_PluginScripts"
BA_SUBMODULE_URL_DEFAULT="https://github.com/Benedikt-Adams/BA_PluginScripts"
TRANSPORT_SUBMODULE_PATH="${ROOT_DIR}/Submodules/BA_StandaloneTransport"
TRANSPORT_HEADER_PATH="${TRANSPORT_SUBMODULE_PATH}/Source/BAStandaloneTransportController.h"
TRANSPORT_SUBMODULE_URL_DEFAULT="https://github.com/Benedikt-Adams/BA_StandaloneTransport"
AUDIO_FILE_PLAYER_SUBMODULE_PATH="${ROOT_DIR}/Submodules/BA_AudioFilePlayer"
AUDIO_FILE_PLAYER_HEADER_PATH="${AUDIO_FILE_PLAYER_SUBMODULE_PATH}/BA_AudioFilePlayer.h"
AUDIO_FILE_PLAYER_SUBMODULE_URL_DEFAULT="https://github.com/Benedikt-Adams/BA_AudioFilePlayer"
ROOT_COMPILE_COMMANDS_PATH="${ROOT_DIR}/compile_commands.json"
TRANSPORT_COMPILE_COMMANDS_PATH="${TRANSPORT_SUBMODULE_PATH}/compile_commands.json"
AUDIO_FILE_PLAYER_COMPILE_COMMANDS_PATH="${AUDIO_FILE_PLAYER_SUBMODULE_PATH}/compile_commands.json"

CONFIG="Debug"
FORMATS=""
RUN_AFTER_BUILD=0
CLEAN=0
PASSTHROUGH_ARGS=()

usage() {
    cat <<EOF
Usage: Scripts/Build.sh [options]

Options:
  --config <Debug|Release|RelWithDebInfo>   Build configuration (default: Debug)
  --formats <list>                          Format list (examples: VST3,Standalone or "VST3;AAX")
  --run                                     Launch standalone from ./Out after build
  --clean                                   Remove build/output folders before configure
  --help                                    Show this help

Any unknown args are passed through to BA_PluginScripts Build.sh.
Examples:
  Scripts/Build.sh --config Release --formats VST3,AAX --build-installer
  Scripts/Build.sh --config Release --formats VST3 --sign-binaries=1
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --config)
            CONFIG="$2"
            shift 2
            ;;
        --formats)
            FORMATS="$2"
            shift 2
            ;;
        --run)
            RUN_AFTER_BUILD=1
            shift
            ;;
        --clean)
            CLEAN=1
            shift
            ;;
        --help)
            usage
            exit 0
            ;;
        --)
            shift
            PASSTHROUGH_ARGS+=("$@")
            break
            ;;
        *)
            PASSTHROUGH_ARGS+=("$1")
            shift
            ;;
    esac
done

case "${CONFIG}" in
    Debug|Release|RelWithDebInfo)
        ;;
    *)
        echo "Invalid --config '${CONFIG}'. Use Debug, Release, or RelWithDebInfo."
        exit 1
        ;;
esac

ensure_ba_pluginscripts() {
    if [[ -f "${BA_BUILD_SCRIPT}" ]]; then
        return 0
    fi

    echo "BA_PluginScripts not found at ${BA_BUILD_SCRIPT}"

    if ! command -v git >/dev/null 2>&1; then
        echo "git is not available on PATH."
        echo "Install git and run: git submodule update --init --recursive"
        return 1
    fi

    mkdir -p "${ROOT_DIR}/Submodules"

    if [[ -d "${ROOT_DIR}/.git" ]]; then
        echo "Trying to initialize BA_PluginScripts submodule..."
        git -C "${ROOT_DIR}" submodule update --init --recursive "Submodules/BA_PluginScripts" || true
    fi

    if [[ -f "${BA_BUILD_SCRIPT}" ]]; then
        return 0
    fi

    if [[ ! -d "${BA_SUBMODULE_PATH}/.git" ]]; then
        BA_SUBMODULE_URL="$(git config -f "${ROOT_DIR}/.gitmodules" --get submodule.Submodules/BA_PluginScripts.url 2>/dev/null || true)"
        if [[ -z "${BA_SUBMODULE_URL}" ]]; then
            BA_SUBMODULE_URL="${BA_SUBMODULE_URL_DEFAULT}"
        fi

        echo "Submodule still missing. Cloning BA_PluginScripts directly from ${BA_SUBMODULE_URL}..."
        rm -rf "${BA_SUBMODULE_PATH}"
        git clone --depth 1 "${BA_SUBMODULE_URL}" "${BA_SUBMODULE_PATH}" || true
    fi

    if [[ ! -f "${BA_BUILD_SCRIPT}" ]]; then
        echo "Failed to set up BA_PluginScripts."
        echo "Please run: git submodule update --init --recursive"
        return 1
    fi

    return 0
}

ensure_standalone_transport_submodule() {
    if [[ -f "${TRANSPORT_HEADER_PATH}" ]]; then
        return 0
    fi

    echo "BA_StandaloneTransport not found at ${TRANSPORT_SUBMODULE_PATH}"

    if ! command -v git >/dev/null 2>&1; then
        echo "git is not available on PATH."
        echo "Install git and run: git submodule update --init --recursive"
        return 1
    fi

    mkdir -p "${ROOT_DIR}/Submodules"

    if [[ -d "${ROOT_DIR}/.git" ]]; then
        echo "Trying to initialize BA_StandaloneTransport submodule..."
        git -C "${ROOT_DIR}" submodule update --init --recursive "Submodules/BA_StandaloneTransport" || true
    fi

    if [[ -f "${TRANSPORT_HEADER_PATH}" ]]; then
        return 0
    fi

    if [[ ! -d "${TRANSPORT_SUBMODULE_PATH}/.git" ]]; then
        TRANSPORT_SUBMODULE_URL="$(git config -f "${ROOT_DIR}/.gitmodules" --get submodule.Submodules/BA_StandaloneTransport.url 2>/dev/null || true)"
        if [[ -z "${TRANSPORT_SUBMODULE_URL}" ]]; then
            TRANSPORT_SUBMODULE_URL="${TRANSPORT_SUBMODULE_URL_DEFAULT}"
        fi

        echo "Submodule still missing. Cloning BA_StandaloneTransport directly from ${TRANSPORT_SUBMODULE_URL}..."
        rm -rf "${TRANSPORT_SUBMODULE_PATH}"
        git clone --depth 1 "${TRANSPORT_SUBMODULE_URL}" "${TRANSPORT_SUBMODULE_PATH}" || true
    fi

    if [[ ! -f "${TRANSPORT_HEADER_PATH}" ]]; then
        echo "Failed to set up BA_StandaloneTransport."
        echo "Please run: git submodule update --init --recursive"
        return 1
    fi

    return 0
}

ensure_audio_file_player_submodule() {
    if [[ -f "${AUDIO_FILE_PLAYER_HEADER_PATH}" ]]; then
        return 0
    fi

    echo "BA_AudioFilePlayer not found at ${AUDIO_FILE_PLAYER_SUBMODULE_PATH}"

    if ! command -v git >/dev/null 2>&1; then
        echo "git is not available on PATH."
        echo "Install git and run: git submodule update --init --recursive"
        return 1
    fi

    mkdir -p "${ROOT_DIR}/Submodules"

    if [[ -d "${ROOT_DIR}/.git" ]]; then
        echo "Trying to initialize BA_AudioFilePlayer submodule..."
        git -C "${ROOT_DIR}" submodule update --init --recursive "Submodules/BA_AudioFilePlayer" || true
    fi

    if [[ -f "${AUDIO_FILE_PLAYER_HEADER_PATH}" ]]; then
        return 0
    fi

    if [[ ! -d "${AUDIO_FILE_PLAYER_SUBMODULE_PATH}/.git" ]]; then
        AUDIO_FILE_PLAYER_SUBMODULE_URL="$(git config -f "${ROOT_DIR}/.gitmodules" --get submodule.Submodules/BA_AudioFilePlayer.url 2>/dev/null || true)"
        if [[ -z "${AUDIO_FILE_PLAYER_SUBMODULE_URL}" ]]; then
            AUDIO_FILE_PLAYER_SUBMODULE_URL="${AUDIO_FILE_PLAYER_SUBMODULE_URL_DEFAULT}"
        fi

        echo "Submodule still missing. Cloning BA_AudioFilePlayer directly from ${AUDIO_FILE_PLAYER_SUBMODULE_URL}..."
        rm -rf "${AUDIO_FILE_PLAYER_SUBMODULE_PATH}"
        git clone --depth 1 "${AUDIO_FILE_PLAYER_SUBMODULE_URL}" "${AUDIO_FILE_PLAYER_SUBMODULE_PATH}" || true
    fi

    if [[ ! -f "${AUDIO_FILE_PLAYER_HEADER_PATH}" ]]; then
        echo "Failed to set up BA_AudioFilePlayer."
        echo "Please run: git submodule update --init --recursive"
        return 1
    fi

    return 0
}

sync_compile_commands() {
    local candidate=""
    local expected_paths=(
        "${ROOT_DIR}/build/mac/ninja-${CONFIG}/compile_commands.json"
        "${ROOT_DIR}/build/win/ninja-${CONFIG}/compile_commands.json"
        "${ROOT_DIR}/build/linux/ninja-${CONFIG}/compile_commands.json"
    )

    for expected in "${expected_paths[@]}"; do
        if [[ -f "${expected}" ]]; then
            candidate="${expected}"
            break
        fi
    done

    if [[ -z "${candidate}" ]]; then
        shopt -s nullglob globstar
        local discovered=("${ROOT_DIR}"/build/**/compile_commands.json)
        shopt -u globstar nullglob

        if [[ ${#discovered[@]} -gt 0 ]]; then
            candidate="${discovered[0]}"
        fi
    fi

    if [[ -z "${candidate}" ]]; then
        echo "Warning: compile_commands.json was not found under ${ROOT_DIR}/build"
        return
    fi

    if ! ln -sfn "${candidate}" "${ROOT_COMPILE_COMMANDS_PATH}"; then
        cp "${candidate}" "${ROOT_COMPILE_COMMANDS_PATH}"
    fi

    if [[ -d "${TRANSPORT_SUBMODULE_PATH}" ]]; then
        if ! ln -sfn "../../compile_commands.json" "${TRANSPORT_COMPILE_COMMANDS_PATH}"; then
            cp "${ROOT_COMPILE_COMMANDS_PATH}" "${TRANSPORT_COMPILE_COMMANDS_PATH}"
        fi
    fi

    if [[ -d "${AUDIO_FILE_PLAYER_SUBMODULE_PATH}" ]]; then
        if ! ln -sfn "../../compile_commands.json" "${AUDIO_FILE_PLAYER_COMPILE_COMMANDS_PATH}"; then
            cp "${ROOT_COMPILE_COMMANDS_PATH}" "${AUDIO_FILE_PLAYER_COMPILE_COMMANDS_PATH}"
        fi
    fi
}

ensure_ba_pluginscripts || exit 1
ensure_standalone_transport_submodule || exit 1
ensure_audio_file_player_submodule || exit 1

if [[ -z "${FORMATS}" ]]; then
    case "$(uname -s)" in
        Darwin)
            FORMATS="VST3,AAX,AU,Standalone"
            ;;
        MINGW*|MSYS*|CYGWIN*)
            FORMATS="VST3,AAX,Standalone"
            ;;
        *)
            FORMATS="VST3,Standalone"
            ;;
    esac
fi

ba_args=(
    --no-cli-reset
    "--buildconfig=${CONFIG}"
    "--targets=${FORMATS}"
    --sign-binaries=0
)

if [[ ${CLEAN} -eq 1 ]]; then
    ba_args+=(--clean)
fi

if [[ ${#PASSTHROUGH_ARGS[@]} -gt 0 ]]; then
    ba_args+=("${PASSTHROUGH_ARGS[@]}")
fi

"${BA_BUILD_SCRIPT}" "${ba_args[@]}"
sync_compile_commands

if [[ ${RUN_AFTER_BUILD} -eq 1 ]]; then
    PRODUCT_NAME="ProductName"
    if command -v jq >/dev/null 2>&1 && [[ -f "${PRODUCT_CONFIG}" ]]; then
        PRODUCT_NAME_FROM_CONFIG="$(jq -r '.productName // empty' "${PRODUCT_CONFIG}")"
        if [[ -n "${PRODUCT_NAME_FROM_CONFIG}" ]]; then
            PRODUCT_NAME="${PRODUCT_NAME_FROM_CONFIG}"
        fi
    fi

    APP_PATH="${OUT_DIR}/${PRODUCT_NAME}.app"
    EXE_PATH="${OUT_DIR}/${PRODUCT_NAME}.exe"

    if [[ -d "${APP_PATH}" ]]; then
        open "${APP_PATH}"
    elif [[ -f "${EXE_PATH}" ]]; then
        "${EXE_PATH}" &
    else
        echo "Standalone binary was not found in ${OUT_DIR}"
        exit 2
    fi
fi

echo "Build complete. Artifacts are in ./Out"
