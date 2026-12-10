#!/usr/bin/env bash

set -euo pipefail

TEMPLATE_REPO="Benedikt-Adams/Agentic-Plugin-Boilerplate"

print_info() {
  printf "\n[INFO] %s\n" "$1"
}

print_warn() {
  printf "\n[WARN] %s\n" "$1"
}

print_error() {
  printf "\n[ERROR] %s\n" "$1" >&2
}

ensure_homebrew_on_path() {
  if command -v brew >/dev/null 2>&1; then
    return
  fi

  if [[ -x "/opt/homebrew/bin/brew" ]]; then
    export PATH="/opt/homebrew/bin:$PATH"
  elif [[ -x "/usr/local/bin/brew" ]]; then
    export PATH="/usr/local/bin:$PATH"
  elif [[ -x "/home/linuxbrew/.linuxbrew/bin/brew" ]]; then
    export PATH="/home/linuxbrew/.linuxbrew/bin:$PATH"
  fi
}

ensure_homebrew() {
  ensure_homebrew_on_path

  if command -v brew >/dev/null 2>&1; then
    return
  fi

  if ! command -v curl >/dev/null 2>&1; then
    print_error "curl is required to install Homebrew but was not found."
    exit 1
  fi

  print_info "Homebrew was not found. Installing Homebrew..."
  NONINTERACTIVE=1 /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

  ensure_homebrew_on_path

  if ! command -v brew >/dev/null 2>&1; then
    print_error "Homebrew installation completed but brew is still not on PATH."
    print_error "Open a new terminal or add Homebrew to PATH, then retry."
    exit 1
  fi
}

install_brew_formula_if_missing() {
  local command_name="$1"
  local formula_name="$2"

  if command -v "$command_name" >/dev/null 2>&1; then
    return
  fi

  ensure_homebrew
  print_info "Installing ${formula_name} via Homebrew..."

  if ! brew list "$formula_name" >/dev/null 2>&1; then
    brew install "$formula_name"
  fi

  ensure_homebrew_on_path
  hash -r

  if ! command -v "$command_name" >/dev/null 2>&1; then
    print_error "${formula_name} was installed but '${command_name}' is still not available on PATH."
    exit 1
  fi
}

install_gh_if_needed() {
  install_brew_formula_if_missing gh gh
}

ensure_gh_auth() {
  if gh auth status -h github.com >/dev/null 2>&1; then
    return
  fi

  print_info "You are not logged into GitHub CLI. Opening browser login..."
  gh auth login -h github.com -w
}

ensure_https_git_protocol() {
  gh config set -h github.com git_protocol https >/dev/null
}

ensure_git_available() {
  install_brew_formula_if_missing git git
}

ensure_python3_available() {
  install_brew_formula_if_missing python3 python
}

ensure_template_access() {
  if ! gh api user --jq '.login' >/dev/null 2>&1; then
    print_error "Unable to query authenticated user via gh API."
    exit 1
  fi

  if ! gh repo view "$TEMPLATE_REPO" --json isPrivate,nameWithOwner >/dev/null 2>&1; then
    print_error "Cannot access private template repo '$TEMPLATE_REPO'."
    print_error "Make sure your GitHub account has access before continuing."
    exit 1
  fi
}

create_private_repo_from_template() {
  local owner="$1"
  local name="$2"

  gh api -X POST "repos/${TEMPLATE_REPO}/generate" \
    -f owner="$owner" \
    -f name="$name" \
    -F private=true \
    -F include_all_branches=false \
    --jq '.full_name' >/dev/null

  sleep 3
}

wait_for_repo_url() {
  local owner="$1"
  local name="$2"
  local attempts=20
  local url=""

  while ((attempts > 0)); do
    url="$(gh repo view "${owner}/${name}" --json url --jq '.url' 2>/dev/null || true)"
    if [[ -n "$url" ]]; then
      printf "%s" "$url"
      return
    fi

    sleep 1
    ((attempts--))
  done

  print_error "Repository URL for ${owner}/${name} was not available in time."
  exit 1
}

choose_owner() {
  local current_user
  current_user="$(gh api user --jq '.login')"

  orgs=()
  while IFS= read -r org; do
    if [[ -n "$org" ]]; then
      orgs+=("$org")
    fi
  done < <(gh api user/orgs --jq '.[].login')

  owners=("$current_user")
  for org in "${orgs[@]}"; do
    owners+=("$org")
  done

  print_info "Choose where to create the new private repository:"
  local i
  for i in "${!owners[@]}"; do
    printf "  %d) %s\n" "$((i + 1))" "${owners[$i]}"
  done

  while true; do
    printf "Selection [1-%d]: " "${#owners[@]}"
    read -r selection

    if [[ "$selection" =~ ^[0-9]+$ ]] && ((selection >= 1 && selection <= ${#owners[@]})); then
      SELECTED_OWNER="${owners[$((selection - 1))]}"
      return
    fi

    print_warn "Invalid selection."
  done
}

prompt_inputs() {
  while true; do
    printf "\nCompany name (clear display name, e.g. Black Salt Audio): "
    read -r COMPANY_NAME

    if [[ -n "$COMPANY_NAME" ]]; then
      break
    fi

    print_warn "Please enter a non-empty company name."
  done

  while true; do
    printf "New plugin display name (free text, e.g. My Awesome Plugin): "
    read -r PRODUCT_DISPLAY_NAME

    if [[ -n "$PRODUCT_DISPLAY_NAME" ]]; then
      break
    fi

    print_warn "Please enter a non-empty plugin name."
  done

  while true; do
    printf "Do you consider yourself a C++ professional? [y/N]: "
    read -r cpp_answer

    normalized_cpp_answer="$(printf "%s" "$cpp_answer" | tr '[:upper:]' '[:lower:]')"
    case "$normalized_cpp_answer" in
      y|yes)
        CPP_EXPERIENCE="professional"
        break
        ;;
      n|no|"")
        CPP_EXPERIENCE="non-professional"
        break
        ;;
      *)
        print_warn "Please answer y or n."
        ;;
    esac
  done
}

derive_repo_name() {
  local raw_name="$1"
  local py
  py="$(command -v python3 || true)"
  if [[ -z "$py" ]]; then
    print_error "python3 is required to derive a GitHub-safe repo name but was not found."
    exit 1
  fi

  REPO_NAME="$($py - "$raw_name" <<'PY'
import re
import sys

raw = sys.argv[1]
safe = re.sub(r"[^A-Za-z0-9._-]+", "-", raw).strip("-._")
safe = re.sub(r"-+", "-", safe)

if not safe:
    safe = "plugin"

print(safe)
PY
)"
}

slugify_lower_alnum() {
  printf "%s" "$1" | tr '[:upper:]' '[:lower:]' | tr -cd 'a-z0-9'
}

apply_placeholder_replacements() {
  local repo_dir="$1"
  local product_name="$2"
  local company_name="$3"
  local cpp_experience="$4"

  local product_slug
  local company_slug
  product_slug="$(slugify_lower_alnum "$product_name")"
  company_slug="$(slugify_lower_alnum "$company_name")"

  if [[ -z "$product_slug" ]]; then
    product_slug="plugin"
  fi

  if [[ -z "$company_slug" ]]; then
    company_slug="company"
  fi

  local py
  py="$(command -v python3 || true)"
  if [[ -z "$py" ]]; then
    print_error "python3 is required for placeholder replacement but was not found."
    exit 1
  fi

  "$py" - "$repo_dir" "$product_name" "$company_name" "$product_slug" "$company_slug" "$cpp_experience" <<'PY'
import pathlib
import sys

repo = pathlib.Path(sys.argv[1])
product_name = sys.argv[2]
company_name = sys.argv[3]
product_slug = sys.argv[4]
company_slug = sys.argv[5]
cpp_experience = sys.argv[6]

replacements = [
    ("Agentic Plugin Boilerplate", product_name),
    ("Agentic-Plugin-Boilerplate", product_name),
    ("ProductName", product_name),
    ("Product Name", product_name),
    ("CompanyName", company_name),
    ("productname", product_slug),
    ("companyname", company_slug),
    ("com.companyname.productname", f"com.{company_slug}.{product_slug}"),
    ("__CPP_EXPERIENCE__", cpp_experience),
]

  files = [
    "README.md",
    "AGENTS.md",
    "product_config.json",
    "CMakeLists.txt",
    "Source/ProductConfig.cpp",
    "Scripts/Build.sh",
    ".vscode/launch.json",
    ".vscode/tasks.json",
]

for rel in files:
    path = repo / rel
    if not path.exists():
        continue
    text = path.read_text(encoding="utf-8")
    updated = text
    for old, new in replacements:
        updated = updated.replace(old, new)
    if updated != text:
        path.write_text(updated, encoding="utf-8")
PY
}

update_product_config() {
  local repo_dir="$1"
  local product_name="$2"
  local company_name="$3"

  local config_path="$repo_dir/product_config.json"
  if [[ ! -f "$config_path" ]]; then
    return
  fi

  local py
  py="$(command -v python3 || true)"
  if [[ -z "$py" ]]; then
    print_error "python3 is required to update product_config.json but was not found."
    exit 1
  fi

  "$py" - "$config_path" "$product_name" "$company_name" <<'PY'
import json
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
product_name = sys.argv[2]
company_name = sys.argv[3]

data = json.loads(path.read_text(encoding="utf-8"))
data["productName"] = product_name
data["companyName"] = company_name
path.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
PY
}

write_bootstrap_readme() {
  local repo_dir="$1"
  local owner="$2"
  local repo_name="$3"
  local product_name="$4"
  local company_name="$5"
  local cpp_experience="$6"

  local readme_path="$repo_dir/README.md"

  cat > "$readme_path" <<EOF
# ${product_name}

- Repository: ${owner}/${repo_name}
- Product Name: ${product_name}
- Company Name: ${company_name}
- C++ Profile: ${cpp_experience}
- Bootstrapped From: ${TEMPLATE_REPO}
EOF
}

commit_and_push_initial_changes() {
  local repo_dir="$1"

  print_info "Committing bootstrap changes..."
  git -C "$repo_dir" add -A

  if git -C "$repo_dir" diff --cached --quiet; then
    print_warn "No bootstrap changes detected to commit."
    return
  fi

  git -C "$repo_dir" commit -m "Initialize project metadata via bootstrap"

  print_info "Pushing initial bootstrap commit..."
  git -C "$repo_dir" push -u origin HEAD
}

ensure_code_cli_available() {
  if command -v code >/dev/null 2>&1; then
    return 0
  fi

  local code_bin
  for code_bin in \
    "/Applications/Visual Studio Code.app/Contents/Resources/app/bin/code" \
    "/Applications/Visual Studio Code - Insiders.app/Contents/Resources/app/bin/code" \
    "$HOME/Applications/Visual Studio Code.app/Contents/Resources/app/bin/code" \
    "$HOME/Applications/Visual Studio Code - Insiders.app/Contents/Resources/app/bin/code"; do
    if [[ -x "$code_bin" ]]; then
      export PATH="$(dirname "$code_bin"):$PATH"
      return 0
    fi
  done

  return 1
}

main() {
  local script_source script_dir bootstrap_dir
  script_source="${BASH_SOURCE[0]}"
  script_dir="$(cd "$(dirname "$script_source")" && pwd -P)"
  bootstrap_dir="$script_dir"

  print_info "Template bootstrap starting in: $bootstrap_dir"

  install_gh_if_needed
  ensure_gh_auth
  ensure_https_git_protocol
  ensure_git_available
  ensure_python3_available
  ensure_template_access

  choose_owner
  prompt_inputs
  derive_repo_name "$PRODUCT_DISPLAY_NAME"

  if [[ "$REPO_NAME" != "$PRODUCT_DISPLAY_NAME" ]]; then
    print_info "Using GitHub-safe repo name: ${REPO_NAME}"
  fi

  print_info "Creating private repository ${SELECTED_OWNER}/${REPO_NAME} from template..."
  create_private_repo_from_template "$SELECTED_OWNER" "$REPO_NAME"

  local repo_https_url
  repo_https_url="$(wait_for_repo_url "$SELECTED_OWNER" "$REPO_NAME")"

  print_info "Cloning via HTTPS: ${repo_https_url}"
  git clone "$repo_https_url" "$bootstrap_dir/$REPO_NAME"

  local cloned_repo_dir
  cloned_repo_dir="$bootstrap_dir/${REPO_NAME}"

  if [[ ! -d "$cloned_repo_dir" ]]; then
    print_error "Expected cloned directory not found: $cloned_repo_dir"
    exit 1
  fi

  print_info "Initializing submodules..."
  git -C "$cloned_repo_dir" submodule update --init --recursive

  print_info "Applying placeholder replacements..."
  apply_placeholder_replacements "$cloned_repo_dir" "$PRODUCT_DISPLAY_NAME" "$COMPANY_NAME" "$CPP_EXPERIENCE"
  update_product_config "$cloned_repo_dir" "$PRODUCT_DISPLAY_NAME" "$COMPANY_NAME"
  write_bootstrap_readme "$cloned_repo_dir" "$SELECTED_OWNER" "$REPO_NAME" "$PRODUCT_DISPLAY_NAME" "$COMPANY_NAME" "$CPP_EXPERIENCE"
  commit_and_push_initial_changes "$cloned_repo_dir"

  FINAL_REPO_DIR="$cloned_repo_dir"

  print_info "Bootstrap complete."

  if ensure_code_cli_available; then
    print_info "Opening VS Code in: $FINAL_REPO_DIR"
    code "$FINAL_REPO_DIR" >/dev/null 2>&1 || true
  else
    print_warn "VS Code CLI ('code') not found."
    print_info "Fallback next steps:"
    printf "  1) cd %s\n" "$FINAL_REPO_DIR"
    printf "  2) run ./Scripts/Build.sh --config Debug --formats Standalone\n"
  fi
}

main "$@"
