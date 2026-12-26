# Installs this project's dev tools through devkit.
# The tools it needs are listed in devkit.json next to this file.
#
# devkit is cloned into dependencies\devkit (git-ignored) and updated on each
# run. Set $env:DEVKIT_HOME to use a devkit checkout somewhere else instead.
#
# Run it with:  powershell -ExecutionPolicy Bypass -File .\setup.ps1
# Uninstall the project's tools with -Uninstall.
param(
    [switch]$Uninstall
)

$ErrorActionPreference = "Stop"

$DevkitRepoUrl = "https://github.com/mustafa-sibai/devkit"

function Get-DevkitDir {
    if ($env:DEVKIT_HOME) {
        return $env:DEVKIT_HOME
    }
    return Join-Path $PSScriptRoot "dependencies\devkit"
}

$devkit = Get-DevkitDir

if (-not (Test-Path (Join-Path $devkit "setup.ps1"))) {
    Write-Host "Cloning devkit into $devkit..."
    git clone $DevkitRepoUrl $devkit
    if ($LASTEXITCODE -ne 0) {
        throw "git clone failed (exit code $LASTEXITCODE)."
    }
}
elseif (git -C $devkit remote) {
    Write-Host "Updating devkit..."
    git -C $devkit pull --ff-only --quiet
    if ($LASTEXITCODE -ne 0) {
        Write-Warning "Could not update devkit; using the copy in $devkit."
    }
}

$script = "setup.ps1"
if ($Uninstall) {
    $script = "uninstall.ps1"
}& (Join-Path $devkit $script) -Project $PSScriptRoot
exit $LASTEXITCODE
