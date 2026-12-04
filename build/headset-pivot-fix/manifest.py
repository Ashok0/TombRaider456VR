from pathlib import Path
import hashlib,json,shutil
root=Path('build/headset-pivot-fix')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
files=['src/ControllerBodyAnchor.h','src/ControllerBodyAnchor.inl','src/FirstPerson.cpp']
source=[dict(path=name,before=sha(Path('C:/dev/TombRaider123VR')/name),after=sha(root/'123-work'/name)) for name in files]
(root/'source-deployment.json').write_text(json.dumps(source,indent=2))
games={}
for tag,folder in [('123','Tomb Raider I-III Remastered'),('456','Tomb Raider IV-VI Remastered')]:
 game=Path('C:/Program Files (x86)/Steam/steamapps/common')/folder
 games[tag]=dict(game=str(game),ini=sha(game/'TombRaiderVR.ini'),bins={name:dict(before=sha(game/name),after=sha(root/('bin-'+tag)/name)) for name in ['TombRaiderVR.dll','TombRaiderVR.pdb']})
(root/'game-deployment.json').write_text(json.dumps(games,indent=2))
shutil.copy2('build/headset-roomscale/install.py',root/'install.py')
validation=dict(change='Geometric yaw/pitch/roll neck-pivot correction shared by body placement and collision movement; raw camera pose preserved',tests={'geometric_pivot_per_collection':58398,'headset_recording_per_collection':516395,'recorded_frames_per_collection_with_mirrors':125920,'runtime_collision_456':141952,'runtime_recenter_mesh_height_456':187320,'negative_control':'Previous header fails geometric pivot fixture; current headers pass'},builds={'123':'Release x64 passed','456':'Release x64 passed'},antivirus='Start-MpScan custom scans completed; both DLLs remain readable',sources={tag:{name:sha((Path('.') if tag=='456' else root/'123-work')/name) for name in files} for tag in ['123','456']},limitations=['Headset playtest still required; fixed anatomical lever is an approximation','No measured neck/foot ground truth in the supplied recording','Native collision and palette runtime fixtures cover TR4/5; TR1-3 shares adapter tests and builds against its own integration'])
(root/'validation.json').write_text(json.dumps(validation,indent=2))
print('Prepared three TR1-3 source updates and both backed-up DLL/PDB deployments.')
