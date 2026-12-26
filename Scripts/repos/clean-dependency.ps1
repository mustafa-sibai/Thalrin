# Deletes everything a build created in dependencies/<Name>, leaving only the
# cloned source code.
param(
    [Parameter(Mandatory = $true)]
    [string]$Name
)

. "$PSScriptRoot/common.ps1"

$path = Join-Path $DependenciesDir $Name

# Without its own .git, git would run in the Thalrin repo instead.
if (-not (Test-Path (Join-Path $path ".git"))) {
    Write-Host "$Name is not cloned, nothing to clean."
    exit 0
}

Write-Host "Cleaning $Name..."
# -d: folders too, -x: ignored files too, -ff: also repos a build downloaded
git -C $path clean -ffdx --quiet
