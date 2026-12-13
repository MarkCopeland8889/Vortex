# Local-only build. Run with PowerShell 7 after installing Git for Windows.
$ErrorActionPreference='Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)
python scripts/instruments.py --lsp
if($LASTEXITCODE){throw 'Verify the checked LSP/toolchain archives'}
$work=$PWD.Path
$oldPath=$env:Path
$oldShell=$env:SHELL
$oldTmp=$env:TMP
$oldTemp=$env:TEMP
try {
 $env:Path="$work\local\toolchain\mingw64\bin;$work\local\toolchain\php;C:\Program Files\Git\usr\bin;C:\windows\system32;C:\windows"
 $env:SHELL='sh.exe'
 $env:TEMP="$work\local\toolchain"
 $env:TMP=$env:TEMP
 Set-Location -LiteralPath 'third_party\lsp'
 & mingw32-make config "FEATURES=vst3 ui"
 if($LASTEXITCODE){throw 'LSP config failure'}
 & mingw32-make -j5
 if($LASTEXITCODE){throw 'LSP build failure'}
} finally {
 $env:Path=$oldPath
 $env:SHELL=$oldShell
 $env:TMP=$oldTmp
 $env:TEMP=$oldTemp
 Set-Location -LiteralPath $work
}
