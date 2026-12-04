from pathlib import Path
import hashlib,json,shutil
root=Path('build/headset-roomscale')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
files=['src/ControllerBodyAnchor.h','src/ControllerBodyAnchor.inl','src/FirstPerson.cpp']
source=[dict(path=name,before=sha(Path('C:/dev/TombRaider123VR')/name),after=sha(root/'123-work'/name)) for name in files]
(root/'source-deployment.json').write_text(json.dumps(source,indent=2))
games={}
for tag,folder in [('123','Tomb Raider I-III Remastered'),('456','Tomb Raider IV-VI Remastered')]:
 game=Path('C:/Program Files (x86)/Steam/steamapps/common')/folder
 games[tag]=dict(game=str(game),ini=sha(game/'TombRaiderVR.ini'),bins={name:dict(before=sha(game/name),after=sha(root/('bin-'+tag)/name)) for name in ['TombRaiderVR.dll','TombRaiderVR.pdb']})
(root/'game-deployment.json').write_text(json.dumps(games,indent=2))
shutil.copy2('build/roomscale-followup/install.py',root/'install.py')
validation=dict(policy='HMD horizontal displacement, independent of controllers and full-body IK; headset yaw target without intent acquisition',tests={'headset_456':443177,'headset_123':443177,'recorded_frames_per_collection_with_mirrors':107616,'runtime_collision_456':26688,'runtime_recenter_mesh_height_456':144048},builds={'123':'Release x64 passed','456':'Release x64 passed'},antivirus='Start-MpScan custom scans completed; both DLLs remain readable',sources={tag:{name:sha((Path('.') if tag=='456' else root/'123-work')/name) for name in files} for tag in ['123','456']},limitations=['Headset playtest still required','Real horizontal HMD displacement during a planted glance/lean is now positional movement by design','Body facing follows HMD yaw, including glances','Native collision runtime fixture covers TR4/5; TR1-3 shares adapter tests and builds against its own native integration'])
(root/'validation.json').write_text(json.dumps(validation,indent=2))
print(json.dumps(games,indent=2))
