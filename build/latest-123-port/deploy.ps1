$ErrorActionPreference='Stop'
$stage='C:\dev\TombRaider456VR\build\latest-123-port'
$work=Join-Path $stage 'work'
$repo='C:\dev\TombRaider123VR'
$game='C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider I-III Remastered'
$required=@{
    'full-tests.log'='PASS: 5906737 locomotion, gun-control and camera hook checks'
    'reach-tests.log'='PASS: 67830 production torso reach checks'
    'climbing-tests.log'='PASS: 443538 climbing contact and camera checks'
    'turn-tests.log'='PASS: 63234 production stick-turn centering checks'
    'crouch-tests.log'='PASS: 5562 focused crouch-transition checks'
}
foreach($entry in $required.GetEnumerator()) {
    if(!(Get-Content -LiteralPath (Join-Path $stage $entry.Key) -Raw).Contains($entry.Value)) {throw ('Missing validation: '+$entry.Key)}
}
$validated=Get-Content -LiteralPath (Join-Path $stage 'validated-hashes.json') -Raw | ConvertFrom-Json
foreach($entry in $validated.PSObject.Properties) {
    if((Get-FileHash -LiteralPath $entry.Name).Hash -ne $entry.Value) {throw ('Validated input changed: '+$entry.Name)}
}
$manifest=Get-Content -LiteralPath (Join-Path $stage 'manifest.json') -Raw | ConvertFrom-Json
foreach($entry in $manifest) {
    $target=Join-Path $repo $entry.path
    if($entry.original) {
        if((Get-FileHash -LiteralPath $target).Hash -ne $entry.original) {throw ('TR1-3 source changed: '+$entry.path)}
    } elseif(Test-Path -LiteralPath $target) {throw ('New file already exists: '+$entry.path)}
    if((Get-FileHash -LiteralPath (Join-Path $work $entry.path)).Hash -ne $entry.modified) {throw 'Staged source changed.'}
}
if(Get-Process -Name 'tomb*' -ErrorAction SilentlyContinue) {throw 'Close the game before installing.'}
$hashes=Get-Content -LiteralPath (Join-Path $stage 'install-hashes.json') -Raw | ConvertFrom-Json
$dll=Join-Path $game 'TombRaiderVR.dll';$ini=Join-Path $game 'TombRaiderVR.ini'
if((Get-FileHash -LiteralPath $dll).Hash -ne $hashes.dllOriginal) {throw 'Installed DLL changed since staging.'}
if((Get-FileHash -LiteralPath $ini).Hash -ne $hashes.iniOriginal) {throw 'Installed settings changed since staging.'}
if((Get-FileHash -LiteralPath (Join-Path $stage 'TombRaiderVR.ini')).Hash -ne $hashes.iniModified) {throw 'Staged settings changed.'}
$encoding=[Text.Encoding]::GetEncoding(28591)
$before=$encoding.GetString([IO.File]::ReadAllBytes($ini))
$after=$encoding.GetString([IO.File]::ReadAllBytes((Join-Path $stage 'TombRaiderVR.ini')))
if($after.Replace("`r`nFirstPersonWallCollision=1",'') -cne $before) {throw 'Unexpected settings difference.'}
$backup=Join-Path $stage ('before-install-'+(Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path (Join-Path $backup 'game') -Force | Out-Null
foreach($entry in $manifest) {
    if($entry.original) {
        $destination=Join-Path $backup ('source\'+$entry.path)
        New-Item -ItemType Directory -Path (Split-Path $destination) -Force | Out-Null
        Copy-Item -LiteralPath (Join-Path $repo $entry.path) -Destination $destination
    }
}
foreach($name in @('TombRaiderVR.dll','TombRaiderVR.pdb','TombRaiderVR.ini')) {
    $target=Join-Path $game $name
    if(Test-Path -LiteralPath $target) {Copy-Item -LiteralPath $target -Destination (Join-Path $backup ('game\'+$name))}
}
foreach($entry in $manifest) {
    $target=Join-Path $repo $entry.path
    Copy-Item -LiteralPath (Join-Path $work $entry.path) -Destination $target -Force
    if((Get-FileHash -LiteralPath $target).Hash -ne $entry.modified) {throw 'Source copy hash mismatch.'}
}
foreach($name in @('TombRaiderVR.dll','TombRaiderVR.pdb')) {
    $target=Join-Path $game $name;$built=Join-Path $stage ('bin\'+$name)
    Copy-Item -LiteralPath $built -Destination $target -Force
    if((Get-FileHash -LiteralPath $target).Hash -ne (Get-FileHash -LiteralPath $built).Hash) {throw 'Installed build hash mismatch.'}
}
Copy-Item -LiteralPath (Join-Path $stage 'TombRaiderVR.ini') -Destination $ini -Force
if((Get-FileHash -LiteralPath $ini).Hash -ne $hashes.iniModified) {throw 'Installed settings hash mismatch.'}
[pscustomobject]@{
    Source=$repo;Installed=$dll;Backup=$backup;SHA256=(Get-FileHash -LiteralPath $dll).Hash;
    SourceFileCount=$manifest.Count;SettingsChange='FirstPersonWallCollision=1';OtherSettingsUnchanged=$true;
    FullSuiteChecks=5906737;InHeadsetTested=$false;PickupLines='Unconfirmed; no rendering change included'
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $stage 'deployment.json')
Get-Content -LiteralPath (Join-Path $stage 'deployment.json')
