from pathlib import Path
import hashlib,json

stage=Path('C:/dev/TombRaider456VR/build/latest-123-port')
work=stage/'work';repo=Path('C:/dev/TombRaider123VR')
game=Path('C:/Program Files (x86)/Steam/steamapps/common/Tomb Raider I-III Remastered')
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest().upper()
changed=[]
files=list((work/'src').rglob('*'))+list((work/'tests').rglob('*'))+[work/'README.md',work/'TombRaiderVR.vcxproj']
for p in files:
    if not p.is_file():continue
    rel=p.relative_to(work);original=repo/rel
    if not original.exists() or p.read_bytes()!=original.read_bytes():
        changed.append(dict(path=str(rel),original=digest(original) if original.exists() else None,modified=digest(p)))
(stage/'manifest.json').write_text(json.dumps(changed,indent=2))
ini=game/'TombRaiderVR.ini';before=ini.read_bytes()
assert b'FirstPersonWallCollision=' not in before
anchor=b'FirstPersonHeadTranslation=1'
assert before.count(anchor)==1
after=before.replace(anchor,anchor+b'\r\nFirstPersonWallCollision=1')
assert after.replace(b'\r\nFirstPersonWallCollision=1',b'')==before
(stage/'TombRaiderVR.ini').write_bytes(after)
(stage/'original.ini').write_bytes(before)
info=dict(iniOriginal=digest(ini),iniModified=digest(stage/'TombRaiderVR.ini'),
    dllOriginal=digest(game/'TombRaiderVR.dll'),dllBuilt=digest(stage/'bin/TombRaiderVR.dll'),
    pdbBuilt=digest(stage/'bin/TombRaiderVR.pdb'))
(stage/'install-hashes.json').write_text(json.dumps(info,indent=2))
# Hash all staged sources, not just edited files, to tie validation to the build.
validated={str(p):digest(p) for p in (work/'src').rglob('*') if p.is_file()}
validated.update({str(work/e['path']):e['modified'] for e in changed})
validated.update({str(stage/'bin'/name):digest(stage/'bin'/name) for name in ['TombRaiderVR.dll','TombRaiderVR.pdb']})
(stage/'validated-hashes.json').write_text(json.dumps(validated,indent=2))
print('\n'.join(e['path'] for e in changed))
print(f'{len(changed)} changed/new repository files; INI adds only tracked wall collision.')
