# JUCE Plugin Boilerplate (BA_PluginScripts)

Template repository for JUCE audio plugins built with `BA_PluginScripts`.

## Bootstrap Script (Create New Repo From Template)

This repo includes guided bootstrap scripts in `Scripts/Bootstrap`:

- macOS/Linux shell: `Scripts/Bootstrap/CreateFromTemplate.sh`
- Windows PowerShell: `Scripts/Bootstrap/CreateFromTemplate.ps1`

Designed workflow:

1. Copy one script into an empty directory.
2. Run it (or double-click, depending on OS file association).
3. Follow prompts.

The scripts will:

- ensure `gh` is installed,
- ensure you are logged into GitHub CLI,
- verify private access to `Benedikt-Adams/Agentic-Plugin-Boilerplate`,
- let you choose a target owner (user/org) from your available accounts,
- ask whether the maintainer is a C++ professional and persist that in `AGENTS.md`,
- create a **private** repo from this template,
- clone it,
- initialize submodules,
- replace common placeholders (`ProductName`, `CompanyName`, and related identifiers).

## Quick Start

1. Use this repo as a GitHub template.
2. Clone your new repository.
3. Initialize submodules:

```bash
git submodule update --init --recursive
```

4. Edit `product_config.json`.
5. Build:

```bash
./Scripts/Build.sh --config Debug --formats Standalone
```

On Windows (PowerShell):

```powershell
./Scripts/Build.ps1 -Config Debug -Formats Standalone
```

Plugin category reference: [`PLUGIN_CATEGORIES.md`](PLUGIN_CATEGORIES.md)

## Project Configuration

`product_config.json` is the single source of truth for product metadata.

- `productName`
- `companyName`
- `versionNumber`
- `juceRepository`
- `juceRef`
- `appleDevelopmentTeam`
- `auMainType`
- `vst3Categories`
- `aaxCategories`

These values are used in two places:

1. Configure-time (CMake)
2. Runtime (baked into binary, exposed via `ProductConfig::*` static getters)

The following are inferred from `companyName` and `productName`:

- Bundle ID
- Plugin code
- Manufacturer code

Formats are fixed to `VST3`, `AU`, `AAX`, `Standalone` (with platform filtering).

## Categories

See `PLUGIN_CATEGORIES.md` for valid AU/VST3/AAX category values.

## VS Code

This template includes `.vscode/tasks.json` and `.vscode/launch.json` with the same task/launch structure as requested.

It also includes a local product-config editor extension source at `Submodules/BA_ProductConfigEditor`.

- During CMake configure, the project attempts to install that extension automatically (`BA_AUTO_INSTALL_VSCODE_CATEGORY_EXTENSION=ON` by default).
- Preferred path is VSIX install (`npx` + VS Code CLI `code` / `code-insiders`).
- If the VS Code CLI is unavailable, it falls back to unpacked install in `~/.vscode/extensions` (or `%USERPROFILE%/.vscode/extensions` on Windows).
- To disable auto-install for a build, pass `-DBA_AUTO_INSTALL_VSCODE_CATEGORY_EXTENSION=OFF`.
- To force-skip via environment, set `BA_DISABLE_VSCODE_EXTENSION_AUTOINSTALL=1`.

## Standalone Transport

- Includes `Submodules/BA_StandaloneTransport` as a reusable standalone transport fallback.
- In standalone builds, a 100px transport header is shown in the plugin editor.
- Transport state is stored in plugin state as its own child tree (`BAStandaloneTransport`).

## Static Analysis

This repo enables `CMAKE_EXPORT_COMPILE_COMMANDS` and includes a `.clangd` file.
After first configure/build, clangd has full compile context and JUCE includes resolve correctly.
If you use a different build directory than `build/mac/ninja-Debug`, update `.clangd` accordingly.

## Build Output

- Build artifacts are installed to `./Out`.
- JUCE copy step is enabled by default to copy built plugins into system plugin folders after build.
