# Shared setup for the clone and compile scripts. Dot-source it:
#   . "$PSScriptRoot/common.ps1"

# Stop at the first error, including when a program such as git or cmake fails,
# so Task sees the failure and doesn't build what depends on it.
$ErrorActionPreference = "Stop"
$PSNativeCommandUseErrorActionPreference = $true

$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$DependenciesDir = Join-Path $RepoRoot "dependencies"

# Clones a repo into dependencies/<Name> and checks out Ref, a tag or commit.
# If it's already cloned, only makes sure Ref is checked out.
function Get-Dependency {
    param(
        [Parameter(Mandatory = $true)]
        [string]$Name,

        [Parameter(Mandatory = $true)]
        [string]$Url,

        [string]$Ref
    )

    $path = Join-Path $DependenciesDir $Name
    if (Test-Path (Join-Path $path ".git")) {
        Write-Host "$Name is already cloned."
        if ($Ref) {
            git -C $path fetch --tags --quiet
        }
    }
    else {
        Write-Host "Cloning $Name..."
        git clone --quiet $Url $path
    }

    if ($Ref) {
        Write-Host "Checking out $Name $Ref..."
        git -C $path -c advice.detachedHead=false checkout $Ref
    }
}
