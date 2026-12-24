# Builds build\NppListify.dll (64-bit) and runs the tests. The compiler's leftovers are deleted because they contain the path of this folder.
$ErrorActionPreference = 'Stop'
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Visual Studio C++ tools not found' }
$root = (Resolve-Path "$PSScriptRoot\..").Path
New-Item -ItemType Directory -Force "$root\build" | Out-Null
@"
@echo off
call "$vs\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cd /d "%~dp0"
set F=/nologo /O2 /std:c++20 /EHsc /W4 /MT
cl %F% ..\tools\test.cpp /Fe:test.exe || exit /b 1
.\test.exe || exit /b 1
rc /nologo /fo plugin.res ..\src\plugin.rc || exit /b 1
cl %F% /LD /DUNICODE /D_UNICODE /I..\third_party\npp ..\src\plugin.cpp plugin.res /Fe:NppListify.dll /link user32.lib || exit /b 1
del *.obj *.exp *.lib *.res
"@ | Set-Content -Encoding ascii "$root\build\build.cmd"
cmd /c "`"$root\build\build.cmd`"" | Out-Host
if ($LASTEXITCODE) { throw "build failed ($LASTEXITCODE)" }
