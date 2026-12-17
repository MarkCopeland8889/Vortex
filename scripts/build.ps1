param([ValidateSet('Debug','Release')][string]$Config='Release',[ValidateRange(1,12)][int]$Jobs=4,[switch]$Test)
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
$dst="$root\build\$Config"
New-Item -ItemType Directory -Path $dst -Force|Out-Null
if(!(Test-Path 'third_party/JUCE/CMakeLists.txt')){
 $pin='ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a'
 $file="$root\build\juce.tgz"
 curl.exe -fLsS --retry 3 "https://codeload.github.com/juce-framework/JUCE/tar.gz/$pin" -o $file
 if($LASTEXITCODE -or (Get-FileHash $file).Hash -ne '3C9AFF1431B167A504DB8D1723A535EB6A8179058505EAA619F6043A715A3235'){throw 'Check the JUCE archive and release pin'}
 New-Item -ItemType Directory 'third_party/JUCE' -Force|Out-Null
 tar.exe -xzf $file -C third_party/JUCE --strip-components=1
 if($LASTEXITCODE){throw 'JUCE extraction failed'}
}
& "$PSScriptRoot/setup.ps1"
& "$PSScriptRoot/webview.ps1"
if(!(Test-Path 'third_party/music/sfizz.dll') -or !(Test-Path 'third_party/music/tsf.h')){
 python "$PSScriptRoot/instruments.py" --deps
 if($LASTEXITCODE){throw 'Sound engine download failed'}
}
& $cmake -S . -B $dst -G Ninja "-DCMAKE_MAKE_PROGRAM=$ninja" "-DCMAKE_BUILD_TYPE=$Config"
if($LASTEXITCODE){throw 'Configure failed'}
& $cmake --build $dst --parallel $Jobs
if($LASTEXITCODE){throw 'Build failed'}
if($Test){
 & $ctest --test-dir $dst --output-on-failure
 if($LASTEXITCODE){throw 'Verification failed'}
}
