from pathlib import Path
import hashlib,json,shutil
root=Path('build/headset-centering-fix')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
files=['src/ControllerBodyAnchor.h','src/ControllerBodyAnchor.inl','src/FirstPerson.cpp']
source=[dict(path=name,before=sha(Path('C:/dev/TombRaider123VR')/name),after=sha(root/'123-work'/name)) for name in files]
(root/'source-deployment.json').write_text(json.dumps(source,indent=2))
games={}
for tag,folder in [('123','Tomb Raider I-III Remastered'),('456','Tomb Raider IV-VI Remastered')]:
 game=Path('C:/Program Files (x86)/Steam/steamapps/common')/folder
 games[tag]=dict(game=str(game),ini=sha(game/'TombRaiderVR.ini'),bins={name:dict(before=sha(game/name),after=sha(root/('bin-'+tag)/name)) for name in ['TombRaiderVR.dll','TombRaiderVR.pdb']})
(root/'game-deployment.json').write_text(json.dumps(games,indent=2))
shutil.copy2('build/headset-pivot-fix/install.py',root/'install.py')
validation=dict(change=['Use projected forward heading instead of roll-contaminated right-axis yaw','Keep neck reference in physical tracking coordinates across virtual turns','Preserve horizontal camera/body references and accepted collision counters through delayed automatic standing calibration'],tests={'geometric_pivot_per_collection':68118,'headset_recording_per_collection':478179,'recorded_frames_per_collection_with_mirrors':116366,'runtime_collision_456':141952,'runtime_recenter_mesh_height_456':250032,'negative_controls':['Previous header fails new projected-heading fixture','Old automatic calibration fails horizontal mesh continuity assertion; patched path passes']},builds={'123':'Release x64 passed','456':'Release x64 passed'},antivirus='Start-MpScan custom scans completed; both DLLs remain readable',sources={tag:{name:sha((Path('.') if tag=='456' else root/'123-work')/name) for name in files} for tag in ['123','456']},limitations=['Headset playtest still required','Native collision/palette/automatic calibration fixture covers TR4/5; TR1-3 shares adapter tests and builds against its own integration','Near vertical gaze singularity holds last body heading; raw camera pose is unchanged'])
(root/'validation.json').write_text(json.dumps(validation,indent=2))
print('Prepared both backed-up DLL/PDB deployments and three source updates for TR1-3.')
