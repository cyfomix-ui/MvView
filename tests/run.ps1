$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1
if (-not $vs) { throw 'Visual C++ tools not found' }
$outDir = Join-Path $root 'obj\tests'
New-Item -ItemType Directory -Path $outDir -Force | Out-Null
$devcmd = Join-Path $vs 'Common7\Tools\VsDevCmd.bat'
$source = Join-Path $PSScriptRoot 'navigation_tests.cpp'
$exe = Join-Path $outDir 'navigation_tests.exe'
$obj = Join-Path $outDir 'navigation_tests.obj'
$batchPath = Join-Path $outDir 'build-tests.cmd'
$batch = @"
@echo off
call "$devcmd" -arch=x64 -host_arch=x64 >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /utf-8 /MT /O2 /W3 "$source" /Fo"$obj" /Fe"$exe" /link /SUBSYSTEM:CONSOLE advapi32.lib
exit /b %errorlevel%
"@
Set-Content -LiteralPath $batchPath -Value $batch -Encoding ascii
& $env:ComSpec /d /c $batchPath
if ($LASTEXITCODE -ne 0) { throw 'Test build failed' }
& $exe
if ($LASTEXITCODE -ne 0) { throw 'Navigation tests failed' }
