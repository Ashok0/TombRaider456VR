from pathlib import Path
from datetime import datetime
import hashlib
import json
import shutil

root = Path(__file__).resolve().parent
work = root / 'work'
target = Path('C:/dev/TombRaider123VR').resolve()
changes = json.loads((root / 'deployment-manifest.json').read_text())
installed = json.loads((root / 'game-deployment-manifest.json').read_text())
game = Path(installed['game']).resolve()

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

# Validate every destination before making any changes. This includes the
# user's pre-existing uncommitted changes, captured before staging the port.
for entry in changes:
    source = work / entry['path']
    dest = (target / entry['path']).resolve()
    assert target in dest.parents
    assert sha(source) == entry['after'], f'Staged file changed: {source}'
    assert (not dest.exists() if entry['before'] is None else
            dest.exists() and sha(dest) == entry['before']), f'Target changed: {dest}'
for name, hashes in installed['files'].items():
    assert sha(root / 'bin' / name) == hashes['after']
    assert sha(game / name) == hashes['before'], f'Installed file changed: {name}'
assert sha(game / 'TombRaiderVR.ini') == installed['iniBefore']
assert sha(root / 'TombRaiderVR.installed.ini') == installed['iniAfter']

backup = root / ('before-install-' + datetime.now().strftime('%Y%m%d-%H%M%S'))
backup.mkdir()
for entry in changes:
    if entry['before'] is not None:
        saved = backup / 'source' / entry['path']
        saved.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(target / entry['path'], saved)
for name in ['TombRaiderVR.dll', 'TombRaiderVR.pdb', 'TombRaiderVR.ini', 'TombRaiderVR.log']:
    if (game / name).exists():
        (backup / 'game').mkdir(exist_ok=True)
        shutil.copy2(game / name, backup / 'game' / name)
shutil.copy2(root / 'deployment-manifest.json', backup / 'deployment-manifest.json')
for entry in changes:
    dest = target / entry['path']
    dest.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(work / entry['path'], dest)
for name in installed['files']:
    shutil.copy2(root / 'bin' / name, game / name)
shutil.copy2(root / 'TombRaiderVR.installed.ini', game / 'TombRaiderVR.ini')

for entry in changes:
    assert sha(target / entry['path']) == entry['after']
for name, hashes in installed['files'].items():
    assert sha(game / name) == hashes['after']
assert sha(game / 'TombRaiderVR.ini') == installed['iniAfter']
result = {'source': str(target), 'sourceFiles': len(changes), 'game': str(game),
          'backup': str(backup), 'dllSHA256': sha(game / 'TombRaiderVR.dll'),
          'firstPersonWallCollision': 0}
(root / 'installed.json').write_text(json.dumps(result, indent=2))
print(json.dumps(result, indent=2))
