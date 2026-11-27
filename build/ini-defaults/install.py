from pathlib import Path
from datetime import datetime
import hashlib
import json
import shutil

root = Path(__file__).resolve().parent
manifest = json.loads((root / 'deployment-manifest.json').read_text())
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

for tag, record in manifest.items():
    repo, work, game = (Path(record[k]) for k in ['repo', 'work', 'game'])
    assert sha(game / 'TombRaiderVR.ini') == record['ini'], 'Active INI changed'
    for name, hashes in record['sources'].items():
        assert sha(work / name) == hashes['after']
        assert sha(repo / name) == hashes['before' if tag == '123' else 'after']
    for name, hashes in record['bins'].items():
        assert sha(game / name) == hashes['before']
        assert sha(root / ('bin-' + tag) / name) == hashes['after']

backup = root / ('before-install-' + datetime.now().strftime('%Y%m%d-%H%M%S'))
for tag, record in manifest.items():
    saved = backup / tag
    saved.mkdir(parents=True)
    for name in [*record['bins'], 'TombRaiderVR.ini']:
        shutil.copy2(Path(record['game']) / name, saved / name)

for tag, record in manifest.items():
    if tag == '123':
        for name in record['sources']:
            shutil.copy2(Path(record['work']) / name, Path(record['repo']) / name)
    for name in record['bins']:
        shutil.copy2(root / ('bin-' + tag) / name, Path(record['game']) / name)

for tag, record in manifest.items():
    for name, hashes in record['sources'].items():
        assert sha(Path(record['repo']) / name) == hashes['after']
    for name, hashes in record['bins'].items():
        assert sha(Path(record['game']) / name) == hashes['after']
    assert sha(Path(record['game']) / 'TombRaiderVR.ini') == record['ini']
    print(f'TR{tag}: source defaults and installed DLL/PDB verified; active INI unchanged.')
(root / 'installed.json').write_text(json.dumps({'backup': str(backup), 'verified': ['123', '456']}, indent=2))
print(f'Previous installed files backed up to {backup}')
