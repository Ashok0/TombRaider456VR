$ErrorActionPreference='Stop'
$stage='C:\dev\TombRaider456VR\build\crouch-turn123-port'
$work=Join-Path $stage 'work'
$repo='C:\dev\TombRaider123VR'
$game='C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider I-III Remastered'
$tests=Get-Content -LiteralPath (Join-Path $stage 'tests.log') -Raw
foreach($required in @('Crouch/turn/stand: 72 scenarios, 0 failures','PASS: 5562 focused crouch-transition checks','PASS: 5896273 locomotion, gun-control and camera hook checks')) {
 if(!$tests.Contains($required)) {throw 'Required validation missing.'}
}
$hashes=Get-Content -LiteralPath (Join-Path $stage 'validated-hashes.json') -Raw | ConvertFrom-Json
foreach($entry in $hashes.PSObject.Properties) {
 if((Get-FileHash -LiteralPath $entry.Name).Hash -ne $entry.Value) {throw 'Validated source/build changed.'}
}
$manifest=Get-Content -LiteralPath (Join-Path $stage 'manifest.json') -Raw | ConvertFrom-Json
foreach($entry in $manifest) {
 $target=Join-Path $repo $entry.path
 if($entry.original) {
  if((Get-FileHash -LiteralPath $target).Hash -ne $entry.original) {throw 'TR1-3 source changed since staging.'}
 } elseif(Test-Path -LiteralPath $target) {throw 'New regression file already exists.'}
 if((Get-FileHash -LiteralPath (Join-Path $work $entry.path)).Hash -ne $entry.modified) {throw 'Tested change was modified.'}
}
if(Get-Process -Name 'tomb*' -ErrorAction SilentlyContinue) {throw 'Close the game before installing.'}
$installed=Join-Path $game 'TombRaiderVR.dll'
if((Get-FileHash -LiteralPath $installed).Hash -ne '36456C72411830432FD1AFC67AC2A0E52EDB363F203439AA9FD9069859414F22') {throw 'Installed DLL changed since inspection.'}
$ini=Join-Path $game 'TombRaiderVR.ini'
$iniHash=(Get-FileHash -LiteralPath $ini).Hash
$backup=Join-Path $stage ('before-install-'+(Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path (Join-Path $backup 'game') -Force | Out-Null
foreach($entry in $manifest) {
 if($entry.original) {
  $destination=Join-Path $backup ('source\'+$entry.path)
  New-Item -ItemType Directory -Path (Split-Path $destination) -Force | Out-Null
  Copy-Item -LiteralPath (Join-Path $repo $entry.path) -Destination $destination
 }
}
foreach($name in @('TombRaiderVR.dll','TombRaiderVR.pdb')) {
 $target=Join-Path $game $name
 if(Test-Path -LiteralPath $target) {Copy-Item -LiteralPath $target -Destination (Join-Path $backup ('game\'+$name))}
}
foreach($entry in $manifest) {
 $target=Join-Path $repo $entry.path
 Copy-Item -LiteralPath (Join-Path $work $entry.path) -Destination $target -Force
 if((Get-FileHash -LiteralPath $target).Hash -ne $entry.modified) {throw 'Source copy hash mismatch.'}
}
foreach($name in @('TombRaiderVR.dll','TombRaiderVR.pdb')) {
 $target=Join-Path $game $name
 $built=Join-Path $stage ('bin\'+$name)
 Copy-Item -LiteralPath $built -Destination $target -Force
 if((Get-FileHash -LiteralPath $target).Hash -ne (Get-FileHash -LiteralPath $built).Hash) {throw 'Installed hash mismatch.'}
}
if((Get-FileHash -LiteralPath $ini).Hash -ne $iniHash) {throw 'INI changed during installation.'}
[pscustomobject]@{Source=$repo;Installed=$installed;Backup=$backup;SHA256=(Get-FileHash -LiteralPath $installed).Hash;INIUnchanged=$true;InHeadsetTested=$false} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $stage 'deployment.json')
Get-Content -LiteralPath (Join-Path $stage 'deployment.json')
