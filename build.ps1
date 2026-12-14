# Compila y opcionalmente ejecuta MakyBotcho con SFML 2.6 (MSYS2 UCRT64).
# Uso:
#   .\build.ps1          -> solo compila
#   .\build.ps1 -Run     -> compila y ejecuta

param(
    [switch]$Run
)

$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $root

$msys = "C:\msys64\ucrt64"
$gxx = Join-Path $msys "bin\g++.exe"

if (-not (Test-Path $gxx)) {
    throw "No se encontro g++ en $msys. Instala MSYS2 y el toolchain UCRT64."
}
if (-not (Test-Path (Join-Path $msys "include\SFML\Graphics.hpp"))) {
    throw "No se encontro SFML en $msys. Se necesita SFML 2.6.x (no SFML 3.x)."
}

$env:PATH = (Join-Path $msys "bin") + ";" + $env:PATH

New-Item -ItemType Directory -Force "build" | Out-Null

$sources = @(
    "mi_programa.cpp",
    "GameManager.cpp",
    "constantes.cpp"
)

& $gxx -std=c++17 -O2 -o "build\MakyBotcho.exe" @sources `
    -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

if ($LASTEXITCODE -ne 0) {
    throw "La compilacion fallo (codigo $LASTEXITCODE)."
}

# Copiar las DLLs de SFML junto al ejecutable.
Copy-Item (Join-Path $msys "bin\sfml-*-2.dll") "build" -Force

Write-Host "Compilado: build\MakyBotcho.exe" -ForegroundColor Green

if ($Run) {
    # Se ejecuta desde la raiz para que encuentre images/, sounds/ y mapas*.txt.
    & ".\build\MakyBotcho.exe"
}
