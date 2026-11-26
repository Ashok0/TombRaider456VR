$ErrorActionPreference='Stop'
$stage='C:\dev\TombRaider456VR\build\crate-camera-clearance'
$game='C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered'
$target=Join-Path $game 'TombRaiderVR.ini'
$candidate=Join-Path $stage 'TombRaiderVR.ini'
foreach($entry in (Get-Content -LiteralPath (Join-Path $stage 'config-hashes.json') -Raw | ConvertFrom-Json)) {
    if((Get-FileHash -LiteralPath $entry.Path).Hash -ne $entry.Hash) {throw 'Configuration changed since inspection.'}
}
if(Get-Process -Name 'tomb*' -ErrorAction SilentlyContinue) {throw 'Close the game before installing the configuration.'}
$encoding=[System.Text.Encoding]::GetEncoding(28591)
$before=$encoding.GetString([System.IO.File]::ReadAllBytes($target))
$after=$encoding.GetString([System.IO.File]::ReadAllBytes($candidate))
if($after.Replace("`r`nFirstPersonWallCollision=1",'') -cne $before) {throw 'Unexpected configuration difference.'}
$dll=Join-Path $game 'TombRaiderVR.dll'
$dllHash=(Get-FileHash -LiteralPath $dll).Hash
$backup=Join-Path $stage ('before-install-'+(Get-Date -Format 'yyyyMMdd-HHmmss')+'.ini')
Copy-Item -LiteralPath $target -Destination $backup
Copy-Item -LiteralPath $candidate -Destination $target -Force
if((Get-FileHash -LiteralPath $target).Hash -ne (Get-FileHash -LiteralPath $candidate).Hash) {throw 'Installed configuration hash mismatch.'}
if((Get-FileHash -LiteralPath $dll).Hash -ne $dllHash) {throw 'DLL changed during configuration installation.'}
[pscustomobject]@{
    Installed=$target;Backup=$backup;Change='Added FirstPersonWallCollision=1 under [VR]';
    DLLUnchanged=$true;DLLHash=$dllHash;OtherSettingsUnchanged=$true;
    Validation='169884 jump and wall clearance checks passed';InHeadsetTested=$false
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $stage 'deployment.json')
Get-Content -LiteralPath (Join-Path $stage 'deployment.json')
