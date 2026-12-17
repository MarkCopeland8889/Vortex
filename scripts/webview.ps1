# Pin the x64 loader and headers without changing Windows or the user's NuGet cache.
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$version='1.0.3405.78'
$name="microsoft.web.webview2.$version.nupkg"
$expected='D035807B2AABA871E8C014759626F566E96934E6CE6F0587056EE81D5228C373'
$dest=Join-Path $root 'third_party\webview2'
if((Test-Path -LiteralPath "$dest\build\native\x64\WebView2LoaderStatic.lib") -and
   (Test-Path -LiteralPath "$dest\pin.txt") -and (Get-Content -LiteralPath "$dest\pin.txt" -Raw).Trim() -eq $expected){return}
$file=Join-Path $env:USERPROFILE ".nuget\packages\microsoft.web.webview2\$version\$name"
if(!(Test-Path -LiteralPath $file)){
 $file=Join-Path $root "build\$name"
 if(!(Test-Path -LiteralPath $file)){
  curl.exe -fsSL --retry 3 "https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/$version/$name" -o $file
  if($LASTEXITCODE){throw 'WebView2 SDK unavailable'}
 }
}
if((Get-FileHash -LiteralPath $file).Hash -ne $expected){throw 'Unexpected WebView2 SDK archive'}
New-Item -ItemType Directory -Force -Path $dest | Out-Null
$zip=[IO.Compression.ZipFile]::OpenRead($file)
try{
 foreach($entry in $zip.Entries){
  if($entry.FullName -notmatch '^(build/native/(include/[\w.]+\.h|x64/WebView2LoaderStatic\.lib)|LICENSE.txt|NOTICE.txt)$'){continue}
  $path=Join-Path $dest $entry.FullName
  New-Item -ItemType Directory -Force -Path (Split-Path -Parent $path) | Out-Null
  [IO.Compression.ZipFileExtensions]::ExtractToFile($entry,$path,$true)
 }
}finally{$zip.Dispose()}
if(!(Test-Path -LiteralPath "$dest\build\native\include\WebView2.h")){throw 'Missing WebView2 headers'}
Set-Content -LiteralPath "$dest\pin.txt" -Value $expected
