"""Check the bullet-hole bindings in src/BulletDecals.cpp against all four DLLs.

For each build: TriggerRicochetSpark and GetCeiling have the expected
prologues, and the wall-hit return address follows a direct call to
TriggerRicochetSpark inside GetTargetOnLOS with count 8 (r8d) and no smoke
(r9d zeroed). PDB rows are also checked against the symbol names.
"""
from pathlib import Path
import re, struct, subprocess, sys
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

root = Path(__file__).resolve().parents[1]
src = (root / 'src/BulletDecals.cpp').read_text()
rows = [tuple(int(v, 16) for v in re.findall(r'0x[0-9A-F]+', line))
        for line in src.splitlines() if line.strip().startswith('{0x6')]
paths = ['PDB/tomb4.dll', 'PDB/tomb5.dll', 'retail/tomb4.dll', 'retail/tomb5.dll']
assert len(rows) == 4, rows
md = Cs(CS_ARCH_X86, CS_MODE_64)
for path, (stamp, ricochet, wall, ceiling) in zip(paths, rows):
    pe = pefile.PE(str(root / path)); data = pe.get_memory_mapped_image()
    assert pe.FILE_HEADER.TimeDateStamp == stamp, path
    assert data[ricochet:ricochet+5] == bytes.fromhex('48895c2408'), (path, 'ricochet prologue')
    assert data[ceiling:ceiling+9] == bytes.fromhex('405355565741564157'), (path, 'GetCeiling prologue')
    call = wall - 5
    assert data[call] == 0xe8 and wall + struct.unpack_from('<i', data, call+1)[0] == ricochet, (path, 'wall call')
    before = list(md.disasm(data[call-24:call], call-24))
    ops = [i.mnemonic + ' ' + i.op_str for i in before]
    assert any(re.fullmatch(r'(lea r8d, \[r9 \+ 8\]|mov r8d, 8)', o) for o in ops), (path, ops)
    assert any(o == 'xor r9d, r9d' for o in ops), (path, ops)
    if path.startswith('PDB'):
        out = subprocess.run([sys.executable, str(root/'tools/pdbdump.py'), str(root/path),
                              'TriggerRicochetSpark', 'GetCeiling', 'GetTargetOnLOS'],
                             capture_output=True, text=True).stdout
        names = {l.split()[-1]: int(l.split()[0], 16) for l in out.splitlines() if l.startswith('0x')}
        assert names['TriggerRicochetSpark'] == ricochet and names['GetCeiling'] == ceiling, (path, names)
        assert names['GetTargetOnLOS'] < wall < names['GetTargetOnLOS'] + 4000, (path, 'wall site')
    print(f'PASS: {path}: ricochet wall-hit site, prologues and GetCeiling verified')
