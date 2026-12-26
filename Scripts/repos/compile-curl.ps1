param(
    [switch]$Clean = $false
)

. "$PSScriptRoot/common.ps1"
. "$PSScriptRoot/toolchain.ps1"

if ($Clean) {
    Write-Host "Cleaning build directories..."
    Remove-Item -Recurse -Force "$DependenciesDir/curl/build" -ErrorAction SilentlyContinue
    Remove-Item -Recurse -Force "$DependenciesDir/curl/output" -ErrorAction SilentlyContinue
}

Write-Host "Building curl..."
Push-Location "$DependenciesDir/curl"
cmake -S . -B build -G "Visual Studio 18 2026" -A x64 -T "v145,version=$ToolsetVersion" `
    -DCMAKE_SYSTEM_VERSION="$SdkVersion" `
    -DBUILD_SHARED_LIBS=OFF `
    -DCMAKE_INSTALL_PREFIX="$PWD/output" `
    -DCMAKE_PREFIX_PATH="$DependenciesDir/openssl/install;$DependenciesDir/zlib/output" `
    -DCMAKE_FIND_PACKAGE_PREFER_CONFIG=TRUE `
    -DZLIB_ROOT="$DependenciesDir/zlib/output" `
    -DCURL_ZLIB=ON `
    -DCURL_USE_OPENSSL=ON `
    -DOPENSSL_USE_STATIC_LIBS=TRUE `
    -DCURL_USE_LIBPSL=OFF `
    -DCURL_USE_LIBSSH2=OFF `
    -DUSE_LIBIDN2=OFF

cmake --build build --config Debug --parallel
cmake --install build --config Debug
Pop-Location
