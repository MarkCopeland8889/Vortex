param(
 [ValidateRange(1,30600)][int]$Seconds=30600,
 [ValidatePattern('^[0-9A-Za-z-]+$')][string]$Run='endurance04',
 [switch]$StopOnBattery
)
$ErrorActionPreference='Stop'
if($StopOnBattery){
 Add-Type -AssemblyName System.Windows.Forms
 if([System.Windows.Forms.SystemInformation]::PowerStatus.PowerLineStatus -eq 'Offline'){throw 'Choose a shorter test or reconnect power for this run'}
}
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
$interruption=''
$nextSample=[DateTime]::UtcNow
while(!$process.HasExited){
 $before=[DateTime]::UtcNow
 if($before -ge $nextSample){
  $process.Refresh()
  "$($before.ToString('o')),$($process.WorkingSet64),$($process.PrivateMemorySize64),$($process.CPU)" | Add-Content -LiteralPath $memory
  $nextSample=$before.AddSeconds(60)
 }
 if($process.WaitForExit(5000)){break}
 if(([DateTime]::UtcNow-$before).TotalSeconds -gt 30){$interruption='Interrupted while waiting for the next sample'}
 if($StopOnBattery -and [System.Windows.Forms.SystemInformation]::PowerStatus.PowerLineStatus -eq 'Offline'){$interruption='Stopped the silent test after AC power disconnected'}
 if($interruption){
  # Only this script's child, running generated media in the temporary folder.
  if(!$process.HasExited){$process.Kill();$process.WaitForExit()}
  break
 }
}
"Finished $([DateTime]::UtcNow.ToString('o')) exit $($process.ExitCode)" | Add-Content -LiteralPath $report
$rows=@(Import-Csv -LiteralPath $memory)
$log=Join-Path $folder 'endurance.txt'
$events=@(Get-Content -LiteralPath $log -ErrorAction SilentlyContinue)
$lastMeasure=$events | Where-Object { $_ -match 'audio seconds' } | Select-Object -Last 1
if(!$interruption){
 if($lastMeasure -match '^(\d+) audio seconds\s+/\s+([\d.]+) wall seconds'){
  $actual=[double]::Parse($Matches[2],[Globalization.CultureInfo]::InvariantCulture)
  if([int]$Matches[1] -ne $Seconds -or [Math]::Abs($actual-$Seconds) -gt [Math]::Max(3.0,$Seconds*.01)){
   $interruption='Wall time and audio duration differ. Repeat the timed run.'
  }
 }else{$interruption='No timing measurement was recorded'}
}
if($interruption){$interruption | Add-Content -LiteralPath $report}
$complete=!$interruption -and $process.ExitCode -eq 0 -and $events.Count -gt 0 -and $events[-1] -eq 'Workload completed'
$summary=Join-Path $folder 'result.txt'
$finalStatus=if($complete){'Completed'}else{'Failed or incomplete'}
@(
 "Vortex silent workload | $finalStatus"
 "Target $Seconds seconds | exit $($process.ExitCode)"
 $lastMeasure
 if($interruption){$interruption}
 if($rows.Count -gt 0){
  $peak=($rows | ForEach-Object { [long]$_.PrivateBytes } | Measure-Object -Maximum).Maximum
  "Private bytes, first $($rows[0].PrivateBytes), last $($rows[-1].PrivateBytes), peak $peak"
  if($rows.Count -gt 31){
   $base=[long]$rows[30].PrivateBytes
   "Private bytes near the end of recurring edits $base"
   "Change in private bytes after that sample $([long]$rows[-1].PrivateBytes - $base)"
  }
 }
 if(!$complete){$events | Select-Object -Last 1}
 "The block measure includes owner cleanup. Check over-budget counts separately from silence and transport failures."
) | Set-Content -LiteralPath $summary
if(!$complete){exit 1}
exit 0
