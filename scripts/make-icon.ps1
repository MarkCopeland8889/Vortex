$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)
$sizes = @(16,24,32,48,64,128,256)
$png = @{}
foreach($size in $sizes) {
  $img = [IO.File]::ReadAllBytes((Join-Path $PWD "build/Release/views/mark$size.png"))
  if ($img.Length -lt 140 -or $img[0] -ne 137) {throw 'Render the icons with --screens first'}
  $png[$size] = $img
}
$file = [IO.BinaryWriter]::new([IO.File]::Create((Join-Path $PWD 'src/Vortex.ico')))
try {
  $file.Write([uint16]0)
  $file.Write([uint16]1)
  $file.Write([uint16]$sizes.Count)
  $offset = 6 + 16*$sizes.Count
  foreach($size in $sizes) {
    $file.Write([byte]($size % 256))
    $file.Write([byte]($size % 256))
    $file.Write([uint16]0)
    $file.Write([uint16]1)
    $file.Write([uint16]32)
    $file.Write([uint32]$png[$size].Length)
    $file.Write([uint32]$offset)
    $offset += $png[$size].Length
  }
  foreach($size in $sizes) {$file.Write($png[$size])}
} finally { $file.Dispose() }
