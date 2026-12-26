. "$PSScriptRoot/common.ps1"

Get-Dependency -Name "protobuf" -Url "git@github.com:protocolbuffers/protobuf.git" -Ref "v36.1"
git -C "$DependenciesDir/protobuf" submodule update --init --recursive
