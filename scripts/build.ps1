param(
    [string]$BuildRoot = (Join-Path $PSScriptRoot '../build'),
    [string]$OutputRoot = (Join-Path $PSScriptRoot '../dist'),
    [switch]$Models
)
$ErrorActionPreference = 'Stop'
$sourceRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$modelOption = if ($Models) { 'ON' } else { 'OFF' }
& cmake -S $sourceRoot -B $BuildRoot -G 'Visual Studio 17 2022' -A x64 "-DTOY_BUILD_MODEL_TOOLS=$modelOption"
if ($LASTEXITCODE -ne 0) { throw 'CMake configuration failed.' }
& cmake --build $BuildRoot --config Release --target toy_ghq
if ($LASTEXITCODE -ne 0) { throw 'C++ decoder build failed.' }
if ($Models) {
    & cmake --build $BuildRoot --config Release --target toy_model
    if ($LASTEXITCODE -ne 0) { throw 'C++ model exporter build failed.' }
}
New-Item -ItemType Directory -Path $OutputRoot -Force | Out-Null
Copy-Item -LiteralPath (Join-Path $BuildRoot 'Release/toy_ghq.exe') `
    -Destination (Join-Path $OutputRoot 'toy_ghq.exe')
Write-Output (Join-Path $OutputRoot 'toy_ghq.exe')
if ($Models) {
    foreach ($name in @('toy_model.exe', 'z.dll')) {
        Copy-Item -LiteralPath (Join-Path $BuildRoot "Release/$name") -Destination (Join-Path $OutputRoot $name)
    }
    Write-Output (Join-Path $OutputRoot 'toy_model.exe')
}
