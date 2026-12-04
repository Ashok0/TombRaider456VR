from pathlib import Path
from datetime import datetime
import hashlib
import json
import shutil

root = Path(__file__).resolve().parent
source = json.loads((root / 'source-deployment.json').read_text())
games = json.loads((root / 'game-deployment.json').read_text())
target = Path('C:/dev/TombRaider123VR')
def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
for entry in source:
    dest = target / entry['path']
    assert sha(root / '123-work' / entry['path']) == entry['after']
    assert (not dest.exists() if entry['before'] is None else sha(dest) == entry['before'])
for tag, record in games.items():
    game = Path(record['game'])
    assert sha(game / 'TombRaiderVR.ini') == record['ini']
    for name, hashes in record['bins'].items():
        assert (not (game / name).exists() if hashes['before'] is None else sha(game / name) == hashes['before'])
        assert sha(root / ('bin-' + tag) / name) == hashes['after']

backup = root / ('before-install-' + datetime.now().strftime('%Y%m%d-%H%M%S'))
for tag, record in games.items():
    saved = backup / tag
    saved.mkdir(parents=True)
    for name in [*record['bins'], 'TombRaiderVR.ini']:
        if (Path(record['game']) / name).exists():
            shutil.copy2(Path(record['game']) / name, saved / name)
        else:
            assert tag == '123' and name == 'TombRaiderVR.dll' and record['bins'][name]['before'] is None
for entry in source:
    dest = target / entry['path']
    if dest.exists():
        saved = backup / 'source' / entry['path']
        saved.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(dest, saved)
for entry in source:
    shutil.copy2(root / '123-work' / entry['path'], target / entry['path'])
for tag, record in games.items():
    for name in record['bins']:
        shutil.copy2(root / ('bin-' + tag) / name, Path(record['game']) / name)

for entry in source:
    assert sha(target / entry['path']) == entry['after']
for tag, record in games.items():
    for name, hashes in record['bins'].items():
        assert sha(Path(record['game']) / name) == hashes['after']
    assert sha(Path(record['game']) / 'TombRaiderVR.ini') == record['ini']
    print(f'TR{tag}: installed DLL/PDB verified; active INI unchanged.')
(root / 'installed.json').write_text(json.dumps({'backup': str(backup), 'games': games}, indent=2))
print(f'Backup: {backup}')
