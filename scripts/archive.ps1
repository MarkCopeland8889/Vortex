param([string]$Name='Vortex-0.4.0')
$ErrorActionPreference='Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)
if ($Name -notmatch '^Vortex(?:-[a-zA-Z0-9.]+)?$') { throw 'Use a package under out' }
$base=(Resolve-Path -LiteralPath "out\$Name").Path
$version=(Get-Item -LiteralPath "$base\Vortex.exe").VersionInfo.ProductVersion
if ($version -notmatch '^\d+\.\d+\.\d+$') {throw 'No version in file metadata'}
$zip=Join-Path $PWD "out\Vortex-$version-Windows-x64.zip"
if(Test-Path -LiteralPath $zip){throw 'Archive already exists'}
$assets=Import-Csv -LiteralPath "$base\Files.csv"
if (($assets | Where-Object Path -like 'Airwindows\*.dll').Count -ne 100){throw 'Expected the complete bank'}
$items=@($assets)+@([PSCustomObject]@{Path='Files.csv';SHA256=(Get-FileHash -LiteralPath "$base\Files.csv").Hash})
$hashes=@{}
foreach($item in $items){
 $file=$item.Path
 if($file -notmatch '^(Vortex\.exe|Start here\.txt|Files\.csv|Sound catalog\.csv|sfizz\.dll|libwinpthread-1\.dll|(Airwindows|Checks|Examples|Notices|Previews)\\[^\\/:]+|(Sounds|Processors)\\[^/:]+)$' -or $file -match '(^|\\)\.{1,2}(\\|$)'){throw "Unexpected path $file"}
 $src=Join-Path $base $file
 if ((Get-Item -LiteralPath $src).Attributes -band [IO.FileAttributes]::ReparsePoint){throw "Linked path $file"}
 if((Get-FileHash -LiteralPath $src).Hash -ne $item.SHA256){throw "Changed $file"}
 $hashes['Vortex/'+$file.Replace('\','/')]=$item.SHA256
}
$writer=[IO.Compression.ZipFile]::Open($zip,[IO.Compression.ZipArchiveMode]::Create)
try {
 foreach($item in $items){
  $null=[IO.Compression.ZipFileExtensions]::CreateEntryFromFile($writer,(Join-Path $base $item.Path),('Vortex/'+$item.Path.Replace('\','/')),[IO.Compression.CompressionLevel]::Fastest)
 }
} finally {$writer.Dispose()}
$reader=[IO.Compression.ZipFile]::OpenRead($zip)
try{
 if($reader.Entries.Count -ne $hashes.Count){throw 'Archive file count mismatch'}
 foreach($entry in $reader.Entries){
  $stream=$entry.Open()
  try{$digest=(Get-FileHash -InputStream $stream -Algorithm SHA256).Hash}finally{$stream.Dispose()}
  if($hashes[$entry.FullName] -ne $digest){throw "Mismatched archive entry $($entry.FullName)"}
 }
} finally {$reader.Dispose()}
Write-Output "Verified $($items.Count) entries in $zip"
Get-FileHash -LiteralPath $zip | Format-List
