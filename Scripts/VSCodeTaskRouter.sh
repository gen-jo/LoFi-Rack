#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORKSPACE_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

action=""
selection=""
daw=""
prepare_debug_launch=0

case "${OSTYPE:-}" in
  msys*|cygwin*|win32*)
    debug_target_file="${WORKSPACE_ROOT}/.vscode/.vscode-debug-target.exe"
    ;;
  *)
    debug_target_file="${WORKSPACE_ROOT}/.vscode/.vscode-debug-target.app"
    ;;
esac

for arg in "$@"; do
  case "$arg" in
    --action=*)
      action="${arg#*=}"
      ;;
    --selection=*)
      selection="${arg#*=}"
      ;;
    --daw=*)
      daw="${arg#*=}"
      ;;
    --prepare-debug-launch)
      prepare_debug_launch=1
      ;;
  esac
done

if [[ -z "$action" || -z "$selection" ]]; then
  echo "Usage: $0 --action=<build-debug|build-release|build-installer|distribute> --selection=<standalone|plugin|desktop> [--daw=<name>] [--prepare-debug-launch]"
  exit 1
fi

read_product_name() {
  python3 - "$WORKSPACE_ROOT/product_config.json" <<'PY'
import json
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
if not path.exists():
    print("ProductName")
    raise SystemExit(0)

data = json.loads(path.read_text(encoding="utf-8"))
print(data.get("productName", "ProductName"))
PY
}

read_company_name() {
  python3 - "$WORKSPACE_ROOT/product_config.json" <<'PY'
import json
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
if not path.exists():
    print("CompanyName")
    raise SystemExit(0)

data = json.loads(path.read_text(encoding="utf-8"))
print(data.get("companyName", "CompanyName"))
PY
}

canonicalize_daw_key() {
  case "$1" in
    reaper|"REAPER") echo "reaper" ;;
    logic-pro|"Logic Pro") echo "logic-pro" ;;
    ableton-live-11|"Ableton Live 11 Suite") echo "ableton-live-11" ;;
    bitwig|"Bitwig Studio") echo "bitwig" ;;
    fl-studio|"FL Studio 2024") echo "fl-studio" ;;
    cubase-14|"Cubase 14") echo "cubase-14" ;;
    cubase-15|"Cubase 15") echo "cubase-15" ;;
    studio-one-7|"Studio One 7") echo "studio-one-7" ;;
    pro-tools|"Pro Tools Developer") echo "pro-tools" ;;
    pluginval|"pluginval") echo "pluginval" ;;
    plugin-doctor|"PluginDoctor") echo "plugin-doctor" ;;
    *) return 1 ;;
  esac
}

daw_app_path_for_key() {
  case "$1" in
    reaper) echo "/Applications/REAPER.app" ;;
    logic-pro) echo "/Applications/Logic Pro.app" ;;
    ableton-live-11) echo "/Applications/Ableton Live 11 Suite.app" ;;
    bitwig) echo "/Applications/Bitwig Studio.app" ;;
    fl-studio) echo "/Applications/FL Studio 2024.app" ;;
    cubase-14) echo "/Applications/Cubase 14.app" ;;
    cubase-15) echo "/Applications/Cubase 15.app" ;;
    studio-one-7) echo "/Applications/Studio One 7.app" ;;
    pro-tools) echo "/Applications/Pro Tools Developer.app" ;;
    pluginval) echo "/Applications/pluginval.app" ;;
    plugin-doctor) echo "/Applications/PluginDoctor.app" ;;
    *) return 1 ;;
  esac
}

default_daw_key() {
  local candidates=(reaper logic-pro ableton-live-11 bitwig fl-studio cubase-15 cubase-14 studio-one-7 pro-tools pluginval plugin-doctor)
  local key app

  for key in "${candidates[@]}"; do
    app="$(daw_app_path_for_key "$key" || true)"
    if [[ -n "$app" && -d "$app" ]]; then
      echo "$key"
      return 0
    fi
  done

  return 1
}

plugin_format_for_daw_key() {
  case "$1" in
    logic-pro) echo "AU" ;;
    pro-tools) echo "AAX" ;;
    *) echo "VST3" ;;
  esac
}

resolve_daw_key() {
  if [[ -n "$daw" ]]; then
    canonicalize_daw_key "$daw"
    return 0
  fi

  default_daw_key
}

standalone_debug_target_path() {
  local product_name="$1"
  case "${OSTYPE:-}" in
    msys*|cygwin*|win32*)
      echo "${WORKSPACE_ROOT}/Out/${product_name}.exe"
      ;;
    *)
      echo "${WORKSPACE_ROOT}/Out/${product_name}.app"
      ;;
  esac
}

prepare_debug_launch_target() {
  local launch_target="$1"

  if [[ ! -e "$launch_target" && ! -d "$launch_target" ]]; then
    echo "Debug launch target not found: $launch_target"
    exit 10
  fi

  mkdir -p "$(dirname "$debug_target_file")"
  rm -rf "$debug_target_file"

  if ! ln -s "$launch_target" "$debug_target_file" 2>/dev/null; then
    if [[ -f "$launch_target" ]]; then
      cp -f "$launch_target" "$debug_target_file"
    else
      cp -R "$launch_target" "$debug_target_file"
    fi
  fi
}

run_build_command() {
  local -a command=("$@")
  "${command[@]}"
}

product_name="$(read_product_name)"
company_name="$(read_company_name)"

case "$action" in
  build-debug)
    case "$selection" in
      standalone)
        run_build_command "${WORKSPACE_ROOT}/Scripts/Build.sh" --config Debug --formats Standalone
        [[ $prepare_debug_launch -eq 1 ]] && prepare_debug_launch_target "$(standalone_debug_target_path "$product_name")"
        ;;
      plugin)
        daw_key="$(resolve_daw_key || true)"
        if [[ -z "${daw_key:-}" ]]; then
          echo "No supported DAW found. Pass --daw=<name> or install a supported DAW app."
          exit 11
        fi
        plugin_format="$(plugin_format_for_daw_key "$daw_key")"
        run_build_command "${WORKSPACE_ROOT}/Scripts/Build.sh" --config Debug --formats "$plugin_format"
        if [[ $prepare_debug_launch -eq 1 ]]; then
          prepare_debug_launch_target "$(daw_app_path_for_key "$daw_key")"
        fi
        ;;
      *)
        echo "Unknown debug selection: $selection"
        exit 2
        ;;
    esac
    ;;
  build-release)
    case "$selection" in
      standalone)
        run_build_command "${WORKSPACE_ROOT}/Scripts/Build.sh" --config Release --formats Standalone
        [[ $prepare_debug_launch -eq 1 ]] && prepare_debug_launch_target "$(standalone_debug_target_path "$product_name")"
        ;;
      plugin)
        daw_key="$(resolve_daw_key || true)"
        if [[ -z "${daw_key:-}" ]]; then
          echo "No supported DAW found. Pass --daw=<name> or install a supported DAW app."
          exit 11
        fi
        plugin_format="$(plugin_format_for_daw_key "$daw_key")"
        run_build_command "${WORKSPACE_ROOT}/Scripts/Build.sh" --config Release --formats "$plugin_format"
        if [[ $prepare_debug_launch -eq 1 ]]; then
          prepare_debug_launch_target "$(daw_app_path_for_key "$daw_key")"
        fi
        ;;
      *)
        echo "Unknown release selection: $selection"
        exit 3
        ;;
    esac
    ;;
  build-installer)
    run_build_command "${WORKSPACE_ROOT}/Scripts/Build.sh" --config Release --formats VST3,AAX,AU,Standalone --build-installer --disable-plugin-copy-step "--company-name-for-installer-prep=${company_name}" --sign-binaries=1 --windows-signing-service=kms
    ;;
  distribute)
    run_build_command "${WORKSPACE_ROOT}/Scripts/Build.sh" --config Release --formats VST3,AAX,AU,Standalone --build-installer --ship-installer --disable-plugin-copy-step "--company-name-for-installer-prep=${company_name}" --sign-binaries=1 --windows-signing-service=kms
    ;;
  *)
    echo "Unknown action: $action"
    exit 4
    ;;
esac
