$ErrorActionPreference='Stop'
$repo='C:\dev\TombRaider456VR'
$stage=Join-Path $repo 'build\crouch-turn-recovery'
$game='C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered'
foreach($entry in (Get-Content -LiteralPath (Join-Path $stage 'build-hashes.json') -Raw | ConvertFrom-Json)) {
 if((Get-FileHash -LiteralPath $entry.Path).Hash -ne $entry.Hash) {throw 'Tested source/build changed.'}
}
if(Get-Process -Name 'tomb*' -ErrorAction SilentlyContinue) {throw 'Close the game before installing.'}
$target=Join-Path $game 'TombRaiderVR.dll'
if((Get-FileHash -LiteralPath $target).Hash -ne '617A1A9DD8D12666E3D7ECF7171D81FCF05E5F6D2A5479A338B49BD0CB7F3A55') {throw 'Installed DLL changed since inspection.'}
$backup=Join-Path $stage ('before-install-'+(Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path $backup | Out-Null
$ini=Join-Path $game 'TombRaiderVR.ini'
$iniHash=(Get-FileHash -LiteralPath $ini).Hash
foreach($name in @('TombRaiderVR.dll','TombRaiderVR.pdb')) {
 $installed=Join-Path $game $name
 if(Test-Path -LiteralPath $installed) {Copy-Item -LiteralPath $installed -Destination (Join-Path $backup $name)}
 Copy-Item -LiteralPath (Join-Path $stage ('bin\'+$name)) -Destination $installed -Force
 if((Get-FileHash -LiteralPath $installed).Hash -ne (Get-FileHash -LiteralPath (Join-Path $stage ('bin\'+$name))).Hash) {throw 'Installed hash mismatch.'}
}
if((Get-FileHash -LiteralPath $ini).Hash -ne $iniHash) {throw 'INI changed during installation.'}
[pscustomobject]@{Installed=$target;Backup=$backup;SHA256=(Get-FileHash -LiteralPath $target).Hash;INIUnchanged=$true;InHeadsetTested=$false} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $stage 'deployment.json')
Get-Content -LiteralPath (Join-Path $stage 'deployment.json')
