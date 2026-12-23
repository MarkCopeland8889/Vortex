param(
 [ValidateRange(1,30600)][int]$Seconds=30600,
 [ValidatePattern('^[0-9A-Za-z-]+$')][string]$Run='endurance04'
)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$exe=Join-Path $root 'build\Release\Vortex.exe'
$folder=Join-Path $root "build\$Run"
if(Test-Path -LiteralPath $folder){throw 'Choose a fresh run name'}
New-Item -ItemType Directory -Path $folder | Out-Null
$report=Join-Path $folder 'session.txt'
$memory=Join-Path $folder 'memory.csv'
"TimeUTC,WorkingSetBytes,PrivateBytes,CPUSeconds" | Set-Content -LiteralPath $memory
$process=Start-Process -FilePath $exe -ArgumentList '--endurance',('"'+$folder+'"'),$Seconds -WorkingDirectory $folder -WindowStyle Hidden -PassThru
@("Started $([DateTime]::UtcNow.ToString('o'))","Vortex PID $($process.Id)","Target $Seconds seconds","SHA256 $((Get-FileHash -LiteralPath $exe).Hash)") | Set-Content -LiteralPath $report
while(!$process.HasExited){
 $process.Refresh()
 "$([DateTime]::UtcNow.ToString('o')),$($process.WorkingSet64),$($process.PrivateMemorySize64),$($process.CPU)" | Add-Content -LiteralPath $memory
 if($process.WaitForExit(60000)){break}
}
"Finished $([DateTime]::UtcNow.ToString('o')) exit $($process.ExitCode)" | Add-Content -LiteralPath $report
exit $process.ExitCode
