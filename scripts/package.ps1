param([string]$Name='Vortex-0.5.0')
$ErrorActionPreference='Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)
if ($Name -notmatch '^Vortex(?:-[a-zA-Z0-9.]+)?$') { throw 'Use a versioned name under out' }
$root=(Get-Location).Path
$dest=Join-Path $root "out\$Name"
if(Test-Path -LiteralPath $dest){throw "Folder already exists. Use -Name Vortex-v2 or another fresh folder to protect saved work."}
$exe=Join-Path $root 'build\Release\Vortex.exe'
$artifacts=Join-Path $root 'build\Release\verification'
$build=(Get-Item -LiteralPath $exe)
if ($build.VersionInfo.ProductVersion -ne '0.5.0' -or $build.VersionInfo.ProductName -ne 'Vortex' -or $build.VersionInfo.OriginalFilename -ne 'Vortex.exe'){throw 'Incorrect app identity'}
foreach($file in @('results.txt','bank.txt','interface.txt','live-editor.txt','library.txt','browser.txt','performance.txt','release04.txt','release05.txt')){
 $result=Get-Item -LiteralPath (Join-Path $artifacts $file)
 $last=Get-Content -LiteralPath $result.FullName -Tail 1
 if($build.LastWriteTimeUtc -gt $result.LastWriteTimeUtc -or $last -notmatch '^[1-9].*passed$'){throw "Re-run Release -Test first. $file is missing a current pass."}
}
foreach($pair in @(@('stock.txt','RENDER Surge XT'),@('sounds.txt','PASS library render'))){
 $report=Get-Item -LiteralPath (Join-Path $artifacts $pair[0])
 if($build.LastWriteTimeUtc -gt $report.LastWriteTimeUtc -or !(Get-Content -LiteralPath $report.FullName -Tail 1).StartsWith($pair[1])){throw "Run the stock and sounds checks before packaging"}
}
if ((Select-String -Path (Join-Path $artifacts 'stock.txt') -Pattern '^PASS ').Count -ne 200){throw 'Stock catalog mismatch'}
$bank=Import-Csv 'scripts/bank.csv'
if ($bank.Count -ne 100 -or ($bank.name|Sort-Object -Unique).Count -ne 100) {throw 'Unexpected effect inventory'}
foreach($row in $bank){
 $item=Join-Path $root ('build\Airwindows\'+$row.name+'64.dll')
 if((Get-FileHash -LiteralPath $item).Hash -ne $row.sha256){throw "Hash mismatch for $item"}
}
foreach($sub in @('Airwindows','Examples','Notices','Checks','Previews')){New-Item -ItemType Directory -Path (Join-Path $dest $sub) -Force | Out-Null}
Copy-Item -LiteralPath $exe -Destination $dest
foreach ($file in @('sfizz.dll','libwinpthread-1.dll')) {Copy-Item -LiteralPath (Join-Path $build.DirectoryName $file) -Destination $dest}
foreach ($sub in @('Sounds','Processors')){
 $source=Join-Path $root "build/$sub"
 if(Get-ChildItem -LiteralPath $source -Recurse -Attributes ReparsePoint){throw 'Linked content detected'}
 Copy-Item -LiteralPath $source -Destination $dest -Recurse
}
foreach ($file in @('docs/SourceIndex.csv','docs/NativeCatalog.csv','docs/SoundLibrary.md','scripts/instruments.lock.json','third_party/music/sfizz-license','third_party/music/tsf.h')){
 Copy-Item -LiteralPath $file -Destination (Join-Path $dest 'Notices')
}
Copy-Item -LiteralPath (Join-Path $artifacts 'Sound catalog.csv') -Destination $dest
Copy-Item -LiteralPath 'START-HERE.md' -Destination (Join-Path $dest 'Start here.txt')
foreach($row in $bank){
 $item=Join-Path $root ('build\Airwindows\'+$row.name+'64.dll')
 Copy-Item -LiteralPath $item -Destination (Join-Path $dest 'Airwindows')
}
Copy-Item -LiteralPath 'third_party/webview2/LICENSE.txt' -Destination (Join-Path $dest 'Notices\WebView2-LICENSE.txt')
Copy-Item -LiteralPath 'third_party/webview2/NOTICE.txt' -Destination (Join-Path $dest 'Notices\WebView2-NOTICE.txt')
Copy-Item -LiteralPath 'docs/Airwindows-LICENSE.txt' -Destination (Join-Path $dest 'Notices\Airwindows.txt')
Copy-Item -LiteralPath 'third_party/JUCE/LICENSE.md' -Destination (Join-Path $dest 'Notices\JUCE.md')
Copy-Item -LiteralPath 'third_party/granite/LICENSE' -Destination (Join-Path $dest 'Notices\Granite.txt')
Copy-Item -LiteralPath 'third_party/fst/LICENSE' -Destination (Join-Path $dest 'Notices\FST.txt')
Copy-Item -LiteralPath 'third_party/JUCE/modules/juce_audio_processors_headless/format_types/VST3_SDK/LICENSE.txt' -Destination (Join-Path $dest 'Notices\VST3.txt')
Copy-Item -LiteralPath 'scripts/bank.csv' -Destination (Join-Path $dest 'Notices\Effects.csv')
foreach($asset in @('Singularity05.vtxsong','Singularity05.wav','Violet Hours.wav','Violet Hours.vtxsong','score.mid','Library.vtxsong','Library.wav','Surge.vtxsong','Surge.wav')){
 Copy-Item -LiteralPath (Join-Path $artifacts $asset) -Destination (Join-Path $dest 'Examples')
}
foreach($check in @('bank.txt','results.txt','interface.txt','stock.txt','sounds.txt','live-editor.txt','library.txt','browser.txt','performance.txt','release04.txt','release05.txt')){
 Copy-Item -LiteralPath (Join-Path $artifacts $check) -Destination (Join-Path $dest 'Checks')
}
foreach($view in @('Start','Arrange','Synth','Mixer','Filter','Pads','Voicing','Automation','Inserts','Piano','Library','AI','Edit','Pattern1','Pattern2','Pattern3','EQ','Dynamics','Singularity','Inserts05','Projects05')){
 Copy-Item -LiteralPath "build/Release/views/$view.png" -Destination (Join-Path $dest 'Previews')
}
python "$PSScriptRoot/manifest.py" $Name
if($LASTEXITCODE){throw 'Portable build does not match the tested inputs'}
Write-Output "Prepared $dest\Vortex.exe with Singularity, EQ, Dynamics, $($bank.Count) Airwindows effects and 200 stock VST3 classes."
