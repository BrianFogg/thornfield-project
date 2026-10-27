$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$thornfieldDir = Join-Path $repoRoot "thornfield"

Write-Host "=== Thornfield: Build Debug (Windows) ==="

Push-Location $thornfieldDir
try {
    cmake --build --preset windows-debug

    if ($LASTEXITCODE -ne 0) {
        throw "CMake build failed."
    }

    Write-Host ""
    Write-Host "Build complete."
}
finally {
    Pop-Location
}
