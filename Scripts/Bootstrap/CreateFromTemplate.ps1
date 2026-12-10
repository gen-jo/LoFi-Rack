Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$TemplateRepo = "Benedikt-Adams/Agentic-Plugin-Boilerplate"

function Write-Info([string]$Message) {
    Write-Host "`n[INFO] $Message"
}

function Write-WarnLine([string]$Message) {
    Write-Host "`n[WARN] $Message" -ForegroundColor Yellow
}

function Ensure-PathContains([string[]]$CandidateDirs) {
    foreach ($dir in $CandidateDirs) {
        if (-not $dir) {
            continue
        }

        if ((Test-Path $dir -PathType Container) -and ($env:Path -notlike "*$dir*")) {
            $env:Path = "$dir;$env:Path"
        }
    }
}

function Install-WingetPackageIfMissing([string]$CommandName,
                                        [string]$PackageId,
                                        [string]$DisplayName,
                                        [string[]]$PathHints) {
    if (Get-Command $CommandName -ErrorAction SilentlyContinue) {
        return
    }

    if (-not (Get-Command winget -ErrorAction SilentlyContinue)) {
        throw "winget not available. Install $DisplayName manually."
    }

    Write-Info ("Installing {0} via winget..." -f $DisplayName)
    winget install --id $PackageId --exact --source winget --accept-source-agreements --accept-package-agreements

    Ensure-PathContains -CandidateDirs $PathHints

    if (-not (Get-Command $CommandName -ErrorAction SilentlyContinue)) {
        throw "$DisplayName was installed but '$CommandName' is still not available on PATH. Restart terminal and retry."
    }
}

function Ensure-GhInstalled {
    Install-WingetPackageIfMissing `
        -CommandName "gh" `
        -PackageId "GitHub.cli" `
        -DisplayName "GitHub CLI" `
        -PathHints @(
            (Join-Path $env:ProgramFiles "GitHub CLI"),
            (Join-Path ${env:ProgramFiles(x86)} "GitHub CLI")
        )
}

function Ensure-GhAuth {
    $statusOk = $true
    try {
        gh auth status -h github.com *> $null
    }
    catch {
        $statusOk = $false
    }

    if (-not $statusOk) {
        Write-Info "You are not logged into GitHub CLI. Opening browser login..."
        gh auth login -h github.com -w
    }
}

function Ensure-HttpsGitProtocol {
    gh config set -h github.com git_protocol https *> $null
}

function Ensure-GitInstalled {
    Install-WingetPackageIfMissing `
        -CommandName "git" `
        -PackageId "Git.Git" `
        -DisplayName "Git" `
        -PathHints @(
            (Join-Path $env:ProgramFiles "Git\cmd"),
            (Join-Path $env:ProgramFiles "Git\bin"),
            (Join-Path ${env:ProgramFiles(x86)} "Git\cmd"),
            (Join-Path ${env:ProgramFiles(x86)} "Git\bin")
        )
}

function Ensure-TemplateAccess {
    try {
        gh api user --jq ".login" *> $null
        gh repo view $TemplateRepo --json isPrivate,nameWithOwner *> $null
    }
    catch {
        throw "Cannot access private template repo '$TemplateRepo'. Make sure your account has access."
    }
}

function New-PrivateRepoFromTemplate([string]$Owner, [string]$Name) {
    gh api -X POST "repos/$TemplateRepo/generate" -f owner="$Owner" -f name="$Name" -F private=true -F include_all_branches=false --jq ".full_name" *> $null
    Start-Sleep -Seconds 3
}

function Wait-RepoUrl([string]$Owner, [string]$Name) {
    $attempts = 20

    while ($attempts -gt 0) {
        $url = (gh repo view "$Owner/$Name" --json url --jq ".url" 2>$null).Trim()
        if ($url) {
            return $url
        }

        Start-Sleep -Seconds 1
        $attempts--
    }

    throw "Repository URL for $Owner/$Name was not available in time"
}

function Choose-Owner {
    $currentUser = (gh api user --jq ".login").Trim()
    $orgsRaw = gh api user/orgs --jq ".[].login"

    $owners = New-Object System.Collections.Generic.List[string]
    $owners.Add($currentUser)

    if ($orgsRaw) {
        foreach ($line in ($orgsRaw -split "`n")) {
            $value = $line.Trim()
            if ($value) {
                $owners.Add($value)
            }
        }
    }

    Write-Info "Choose where to create the new private repository:"
    for ($i = 0; $i -lt $owners.Count; $i++) {
        Write-Host ("  {0}) {1}" -f ($i + 1), $owners[$i])
    }

    while ($true) {
        $selection = Read-Host ("Selection [1-{0}]" -f $owners.Count)
        $number = 0

        if ([int]::TryParse($selection, [ref]$number) -and $number -ge 1 -and $number -le $owners.Count) {
            return $owners[$number - 1]
        }

        Write-WarnLine "Invalid selection."
    }
}

function ConvertTo-RepoName([string]$DisplayName) {
    $safe = ($DisplayName -replace "[^A-Za-z0-9._-]+", "-").Trim("-", ".", "_")
    $safe = [regex]::Replace($safe, "-+", "-")

    if (-not $safe) {
        return "plugin"
    }

    return $safe
}

function Prompt-Inputs {
    $productName = ""
    $companyName = ""

    while ($true) {
        $companyName = (Read-Host "Company name (clear display name, e.g. Black Salt Audio)").Trim()

        if ($companyName) {
            break
        }

        Write-WarnLine "Please enter a non-empty company name."
    }

    while ($true) {
        $productName = (Read-Host "New plugin display name (free text, e.g. My Awesome Plugin)").Trim()

        if ($productName) {
            break
        }

        Write-WarnLine "Please enter a non-empty plugin name."
    }

    $repoName = ConvertTo-RepoName -DisplayName $productName

    $cppExperience = ""
    while ($true) {
        $cppAnswer = (Read-Host "Do you consider yourself a C++ professional? [y/N]").Trim().ToLowerInvariant()

        if ($cppAnswer -in @("y", "yes")) {
            $cppExperience = "professional"
            break
        }

        if ($cppAnswer -in @("", "n", "no")) {
            $cppExperience = "non-professional"
            break
        }

        Write-WarnLine "Please answer y or n."
    }

    return @{
        RepoName = $repoName
        ProductName = $productName
        CompanyName = $companyName
        CppExperience = $cppExperience
    }
}

function Get-Slug([string]$InputText, [string]$Fallback) {
    $slug = ($InputText.ToLowerInvariant() -replace "[^a-z0-9]", "")
    if (-not $slug) {
        return $Fallback
    }
    return $slug
}

function Replace-Placeholders([string]$RepoDir, [string]$ProductName, [string]$CompanyName, [string]$CppExperience) {
    $productSlug = Get-Slug -InputText $ProductName -Fallback "plugin"
    $companySlug = Get-Slug -InputText $CompanyName -Fallback "company"

    $bundleId = "com.$companySlug.$productSlug"

    $replacements = @(
        @("Agentic Plugin Boilerplate", $ProductName),
        @("Agentic-Plugin-Boilerplate", $ProductName),
        @("ProductName", $ProductName),
        @("Product Name", $ProductName),
        @("CompanyName", $CompanyName),
        @("productname", $productSlug),
        @("companyname", $companySlug),
        @("com.companyname.productname", $bundleId),
        @("__CPP_EXPERIENCE__", $CppExperience)
    )

    $files = @(
        "README.md",
        "AGENTS.md",
        "product_config.json",
        "CMakeLists.txt",
        "Source/ProductConfig.cpp",
        "Scripts/Build.sh",
        ".vscode/launch.json",
        ".vscode/tasks.json"
    )

    foreach ($relativePath in $files) {
        $path = Join-Path $RepoDir $relativePath
        if (-not (Test-Path $path -PathType Leaf)) {
            continue
        }

        $content = [System.IO.File]::ReadAllText($path)
        $updated = $content

        foreach ($pair in $replacements) {
            $updated = $updated.Replace($pair[0], $pair[1])
        }

        if ($updated -ne $content) {
            [System.IO.File]::WriteAllText($path, $updated)
        }
    }
}

function Update-ProductConfig([string]$RepoDir, [string]$ProductName, [string]$CompanyName) {
    $path = Join-Path $RepoDir "product_config.json"
    if (-not (Test-Path $path -PathType Leaf)) {
        return
    }

    $json = Get-Content -LiteralPath $path -Raw | ConvertFrom-Json
    $json.productName = $ProductName
    $json.companyName = $CompanyName

    $updated = $json | ConvertTo-Json -Depth 10
    [System.IO.File]::WriteAllText($path, $updated + [Environment]::NewLine)
}

function Write-BootstrapReadme([string]$RepoDir,
                               [string]$Owner,
                               [string]$RepoName,
                               [string]$ProductName,
                               [string]$CompanyName,
                               [string]$CppExperience) {
    $path = Join-Path $RepoDir "README.md"
    $lines = @(
        "# $ProductName",
        "",
        "- Repository: $Owner/$RepoName",
        "- Product Name: $ProductName",
        "- Company Name: $CompanyName",
        "- C++ Profile: $CppExperience",
        "- Bootstrapped From: $TemplateRepo"
    )

    $content = ($lines -join [Environment]::NewLine)

    [System.IO.File]::WriteAllText($path, $content.TrimStart() + [Environment]::NewLine)
}

function Commit-AndPushInitialChanges([string]$RepoDir) {
    Write-Info "Committing bootstrap changes..."
    git -C $RepoDir add -A

    git -C $RepoDir diff --cached --quiet
    if ($LASTEXITCODE -eq 0) {
        Write-WarnLine "No bootstrap changes detected to commit."
        return
    }

    git -C $RepoDir commit -m "Initialize project metadata via bootstrap"

    Write-Info "Pushing initial bootstrap commit..."
    git -C $RepoDir push -u origin HEAD
}

function Ensure-CodeCliAvailable {
    if (Get-Command code -ErrorAction SilentlyContinue) {
        return $true
    }

    $candidateBins = @(
        (Join-Path $env:LOCALAPPDATA "Programs\Microsoft VS Code\bin"),
        (Join-Path $env:LOCALAPPDATA "Programs\Microsoft VS Code Insiders\bin"),
        (Join-Path $env:ProgramFiles "Microsoft VS Code\bin"),
        (Join-Path ${env:ProgramFiles(x86)} "Microsoft VS Code\bin")
    )

    foreach ($binDir in $candidateBins) {
        if (-not $binDir) {
            continue
        }

        if ((Test-Path (Join-Path $binDir "code.cmd") -PathType Leaf) -or
            (Test-Path (Join-Path $binDir "code.exe") -PathType Leaf)) {
            if ($env:Path -notlike "*$binDir*") {
                $env:Path = "$binDir;$env:Path"
            }

            return [bool](Get-Command code -ErrorAction SilentlyContinue)
        }
    }

    return $false
}

function Main {
    $bootstrapDir = $PSScriptRoot
    if (-not $bootstrapDir) {
        $bootstrapDir = Split-Path -Parent $MyInvocation.MyCommand.Path
    }

    Write-Info ("Template bootstrap starting in: " + $bootstrapDir)

    Ensure-GhInstalled
    Ensure-GhAuth
    Ensure-HttpsGitProtocol
    Ensure-GitInstalled
    Ensure-TemplateAccess

    $owner = Choose-Owner
    $inputs = Prompt-Inputs

    $repoName = $inputs.RepoName
    $productName = $inputs.ProductName
    $companyName = $inputs.CompanyName
    $cppExperience = $inputs.CppExperience

    if ($repoName -ne $productName) {
        Write-Info ("Using GitHub-safe repo name: " + $repoName)
    }

    Write-Info ("Creating private repository {0}/{1} from template..." -f $owner, $repoName)
    New-PrivateRepoFromTemplate -Owner $owner -Name $repoName

    $repoUrl = Wait-RepoUrl -Owner $owner -Name $repoName

    Write-Info ("Cloning via HTTPS: {0}" -f $repoUrl)
    git clone "$repoUrl" (Join-Path $bootstrapDir $repoName)

    $clonedRepoDir = Join-Path $bootstrapDir $repoName
    if (-not (Test-Path $clonedRepoDir -PathType Container)) {
        throw "Expected cloned directory not found: $clonedRepoDir"
    }

    Write-Info "Initializing submodules..."
    git -C $clonedRepoDir submodule update --init --recursive

    Write-Info "Applying placeholder replacements..."
    Replace-Placeholders -RepoDir $clonedRepoDir -ProductName $productName -CompanyName $companyName -CppExperience $cppExperience
    Update-ProductConfig -RepoDir $clonedRepoDir -ProductName $productName -CompanyName $companyName
    Write-BootstrapReadme -RepoDir $clonedRepoDir -Owner $owner -RepoName $repoName -ProductName $productName -CompanyName $companyName -CppExperience $cppExperience
    Commit-AndPushInitialChanges -RepoDir $clonedRepoDir

    $finalRepoDir = $clonedRepoDir

    Write-Info "Bootstrap complete."

    if (Ensure-CodeCliAvailable) {
        Write-Info ("Opening VS Code in: " + $finalRepoDir)
        try {
            code $finalRepoDir *> $null
        }
        catch {
        }
    }
    else {
        Write-WarnLine "VS Code CLI ('code') not found."
        Write-Info "Fallback next steps:"
        Write-Host "  1) cd $finalRepoDir"
        Write-Host "  2) run ./Scripts/Build.ps1 -Config Debug -Formats Standalone"
    }
}

Main
