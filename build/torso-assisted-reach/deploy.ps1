$ErrorActionPreference='Stop'
$repo='C:\dev\TombRaider456VR'
$stage=Join-Path $repo 'build\torso-assisted-reach'
$game='C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered'
foreach($entry in (Get-Content -LiteralPath (Join-Path $stage 'build-hashes.json') -Raw | ConvertFrom-Json)) {
 if((Get-FileHash -LiteralPath $entry.Path).Hash -ne $entry.Hash) {throw 'Tested source/build changed.'}
}
if(Get-Process -Name 'tomb*' -ErrorAction SilentlyContinue) {throw 'Close the game before installing.'}
$target=Join-Path $game 'TombRaiderVR.dll'
if((Get-FileHash -LiteralPath $target).Hash -ne 'B1F38668065BE56F3F1E569EA1C52F87E5A5EEA96F909326F2A3E25CD0B9B6E0') {throw 'Installed DLL changed since inspection.'}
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
