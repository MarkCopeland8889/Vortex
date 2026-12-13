$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
Set-Location $root
function Get-VerifiedPack([string]$url,[string]$dest,[string]$digest){
 if(!(Test-Path -LiteralPath $dest) -or (Get-FileHash -LiteralPath $dest).Hash -ne $digest){
    curl.exe -fsSL --retry 3 $url -o "$dest.part"
    if($LASTEXITCODE -or (Get-FileHash "$dest.part").Hash -ne $digest){throw "Unexpected download. Review release and checksum for $url"}
    Move-Item -LiteralPath "$dest.part" -Destination $dest -Force
 }
}
function Get-SourcePack([string]$name,[string]$repo,[string]$commit,[string]$hash) {
 if(Test-Path "third_party/$name/.pin"){if((Get-Content "third_party/$name/.pin") -eq $commit){return}}
 Get-VerifiedPack "https://codeload.github.com/$repo/tar.gz/$commit" "build/$name.tgz" $hash
 New-Item -ItemType Directory -Path "third_party/$name" -Force|Out-Null
 tar.exe -xzf "build/$name.tgz" -C "third_party/$name" --strip-components=1
 if ($LASTEXITCODE){throw "Could not expand $name"}
 Set-Content "third_party/$name/.pin" $commit
}
Get-SourcePack 'granite' 'epsilon-records/granite' 'bed64f02b7464289755a189dcc4b78bce0d1471b' '8D69ED0BEBA7B5FE7176F51C98A489DA3FF7A8B198399239B7C548FF14588229'
Get-SourcePack 'fst' 'pierreguillot/FTS' 'b16f9b7ce8ab9675747e413f2d1b51df8df142df' 'A8B3E08915E8990E0154DBB4193A997D69706AD60D7E7D89402B5BF4E968E2F4'
$bank="$root\build\Airwindows"
$archive="$root\build\WinVST64s.zip"
Get-VerifiedPack 'https://www.airwindows.com/wp-content/uploads/WinVST64s.zip' $archive '4F30CA7586838058535B3E442322D52728104CF627036BB2A710908FE30570A3'
New-Item -ItemType Directory -Path $bank -Force|Out-Null
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zip=[System.IO.Compression.ZipFile]::OpenRead($archive)
try{
 $idx=foreach($item in (Import-Csv "scripts/bank.csv")){
  $leaf=$item.name+'64.dll'
  $entry=$zip.GetEntry("WinVST64s/$leaf")
  if(!$entry){throw "Missing from pinned collection $leaf"}
  $f=Join-Path $bank $leaf
  if (!(Test-Path -LiteralPath $f) -or (Get-FileHash -LiteralPath $f).Hash -ne $item.sha256) {
    [System.IO.Compression.ZipFileExtensions]::ExtractToFile($entry,$f,$true)
  }
  $sha=(Get-FileHash -LiteralPath $f).Hash
  if($item.sha256 -and ($sha -ne $item.sha256)){throw "Bad asset $leaf"}
  [PSCustomObject]@{category=$item.category;name=$item.name;sha256=$sha;bytes=$entry.Length}
 }
 $idx | Export-Csv "$root/build/verified.csv" -NoTypeInformation -Encoding ascii
 Copy-Item -LiteralPath "docs/Airwindows-LICENSE.txt" -Destination "$bank/LICENSE.txt" -Force
}finally{$zip.Dispose()}
