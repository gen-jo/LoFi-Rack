param(
    [ValidateSet("Debug", "Release", "RelWithDebInfo")]
    [string]$Config = "Debug",

    [string]$Formats = "",

    [switch]$Run,

    [switch]$Clean,

    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]]$PassthroughArgs
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$rootDir = (Resolve-Path (Join-Path $scriptDir "..")).Path
$buildSh = Join-Path $rootDir "Scripts/Build.sh"
$isWindowsHost = $false

if (Get-Variable -Name IsWindows -ErrorAction SilentlyContinue) {
    $isWindowsHost = [bool]$IsWindows
}
else {
    $isWindowsHost = ($env:OS -eq "Windows_NT")
}

if (-not (Test-Path $buildSh)) {
    throw "Build wrapper not found at: $buildSh"
}

function Get-GitBashPath {
    $bashCommand = Get-Command bash.exe -ErrorAction SilentlyContinue
    if ($null -ne $bashCommand) {
        return $bashCommand.Source
    }

    $candidates = @(
        if ($env:ProgramFiles) { Join-Path $env:ProgramFiles "Git/bin/bash.exe" },
        if (${env:ProgramFiles(x86)}) { Join-Path ${env:ProgramFiles(x86)} "Git/bin/bash.exe" },
        if ($env:LocalAppData) { Join-Path $env:LocalAppData "Programs/Git/bin/bash.exe" },
        "C:/Program Files/Git/bin/bash.exe",
        "C:/Program Files (x86)/Git/bin/bash.exe"
    ) | Where-Object { -not [string]::IsNullOrWhiteSpace($_) -and (Test-Path $_) }

    if ($candidates.Count -gt 0) {
        return $candidates[0]
    }

    return $null
}

function Ensure-GitBash {
    if (-not $isWindowsHost) {
        $bashCommand = Get-Command bash -ErrorAction SilentlyContinue
        if ($null -eq $bashCommand) {
            throw "bash was not found on PATH. Please install bash and retry."
        }

        return $bashCommand.Source
    }

    $bashPath = Get-GitBashPath
    if ($null -ne $bashPath) {
        return $bashPath
    }

    $winget = Get-Command winget -ErrorAction SilentlyContinue
    if ($null -eq $winget) {
        throw "Git Bash was not found and winget is unavailable. Install Git for Windows manually: https://git-scm.com/download/win"
    }

    Write-Host "Git Bash not found. Installing Git for Windows via winget..."
    & $winget.Source install --id Git.Git --exact --source winget --accept-package-agreements --accept-source-agreements --silent
    if ($LASTEXITCODE -ne 0 -and $LASTEXITCODE -ne 3010) {
        throw "Failed to install Git for Windows via winget (exit code $LASTEXITCODE)."
    }

    $bashPath = Get-GitBashPath
    if ($null -eq $bashPath) {
        throw "Git installation completed but bash.exe was not found. Restart the shell and retry."
    }

    return $bashPath
}

$bashPath = Ensure-GitBash

$bashArgs = @($buildSh, "--config", $Config)

if (-not [string]::IsNullOrWhiteSpace($Formats)) {
    $bashArgs += @("--formats", $Formats)
}

if ($Run) {
    $bashArgs += "--run"
}

if ($Clean) {
    $bashArgs += "--clean"
}

if ($null -ne $PassthroughArgs -and $PassthroughArgs.Count -gt 0) {
    $bashArgs += $PassthroughArgs
}

& $bashPath @bashArgs
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
