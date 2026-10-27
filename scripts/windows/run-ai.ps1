param(
    [string]$EntryPoint = "main.py"
)

$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$aiDir = Join-Path $repoRoot "thornfield-ai"
$cppModuleDir = Join-Path $repoRoot "thornfield\build\windows\Debug"
$pythonFile = Join-Path $aiDir $EntryPoint

if (-not (Test-Path $cppModuleDir)) {
    throw "C++ Debug build directory was not found. Run configure-debug.ps1 and build-debug.ps1 first."
}

if (-not (Test-Path $pythonFile)) {
    throw "Python entry point not found: $pythonFile"
}

if ($env:PYTHONPATH) {
    $env:PYTHONPATH = "$cppModuleDir;$env:PYTHONPATH"
}
else {
    $env:PYTHONPATH = $cppModuleDir
}

$env:THORNFIELD_ROOT = $repoRoot

Write-Host "=== Thornfield: AI ==="
Write-Host "Python entry point: $EntryPoint"

Push-Location $aiDir
try {
    python $EntryPoint

    if ($LASTEXITCODE -ne 0) {
        throw "Python AI process exited with an error."
    }
}
finally {
    Pop-Location
}
