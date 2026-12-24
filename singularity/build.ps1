param([ValidateRange(1,12)][int]$Jobs=3,[switch]$Test)
$ErrorActionPreference='Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)
$root=(Get-Location).Path
$vs=& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if(!$vs){ throw "Install Visual Studio C++ x64 build tools, Windows SDK and CMake support" }
$cmake="$vs\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
$ctest="$vs\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\ctest.exe"
$ninja="$vs\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"
if(!$env:VSCMD_VER){
 & "$vs\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
}
$dst="$root\build\Singularity"
& $cmake -S "$root\singularity" -B "$dst" -G Ninja "-DCMAKE_MAKE_PROGRAM=$ninja" -DCMAKE_BUILD_TYPE=Release
if($LASTEXITCODE){throw 'Configuration failed'}
& $cmake --build "$dst" --parallel $Jobs
if($LASTEXITCODE){throw 'Build failed'}
if($Test){
 & $ctest --test-dir "$dst" --output-on-failure
 if($LASTEXITCODE){throw 'Checks failed'}
}
