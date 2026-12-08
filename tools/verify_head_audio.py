"""Check the head-relative audio bindings in src/HeadAudio.cpp against all four DLLs.

Row: {stamp, SoundEffect, GetPanVolume, phd_Viewer, CamYRot,
      S_SoundPlaySample, S_SoundPlaySampleLooped, LaSlot}.

For each build:
  * SoundEffect and GetPanVolume start with the hooked prologues;
  * SoundEffect reads phd_Viewer.x/y/z (+0/+4/+8) and CamYRot;
  * GetPanVolume reads camera.pos.x/y/z (camera +0/+4/+8, camera RVA from that
    build's GameDll.cpp row) and CamYRot;
  * S_SoundPlaySample(Looped) start with the hooked prologue and are each
    called directly from SoundEffect;
  * SoundEffect's slot loops run exactly over LaSlot: they reference
    &LaSlot[0].nSampleInfo (+16) and the end bound LaSlot+48*36+16;
  * no other reader of CamYRot (TR5 has two visual effects) is called from
    inside those two, so the temporary value is seen only by them.
PDB rows are also checked against the symbol names.

    python tools\\verify_head_audio.py
"""
from pathlib import Path
import re, subprocess, sys
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_64
from capstone.x86 import X86_OP_MEM, X86_REG_RIP

root = Path(__file__).resolve().parents[1]
src = (root / 'src/HeadAudio.cpp').read_text()
rows = [tuple(int(v, 16) for v in re.findall(r'0x[0-9A-F]+', line))
        for line in src.splitlines() if line.strip().startswith('{0x6')]
assert len(rows) == 4 and all(len(r) >= 8 for r in rows), rows
rows = [r[:8] for r in rows]
dll_src = (root / 'src/GameDll.cpp').read_text()
cams = {int(m.group(1), 16): int(m.group(2), 16) for m in re.finditer(
    r'\{ \d, (0x[0-9A-F]+), L"tomb\d\.dll".*?/\*\s*camera\s*\*/\s*(0x[0-9A-F]+)', dll_src, re.S)}
prologues = {'SoundEffect': bytes.fromhex(re.search(r'kSoundEffectPrologue\[\]=\{([^}]*)\}', src).group(1)
                                          .replace('0x', '').replace(',', '')),
             'GetPanVolume': bytes.fromhex(re.search(r'kPanVolumePrologue\[\]=\{([^}]*)\}', src).group(1)
                                           .replace('0x', '').replace(',', '')),
             'PlaySample': bytes.fromhex(re.search(r'kPlaySamplePrologue\[\]=\{([^}]*)\}', src).group(1)
                                         .replace('0x', '').replace(',', ''))}
paths = ['PDB/tomb4.dll', 'PDB/tomb5.dll', 'retail/tomb4.dll', 'retail/tomb5.dll']
md = Cs(CS_ARCH_X86, CS_MODE_64); md.detail = True


def functions(pe):
    """Whole functions: a chained unwind entry (UNW_FLAG_CHAININFO) is a later
    chunk of the function before it, so it extends that function."""
    out = []
    for e in pe.DIRECTORY_ENTRY_EXCEPTION:
        chained = bool(getattr(e, 'unwindinfo', None) and e.unwindinfo.Flags & 4)
        if chained and out and out[-1][1] == e.struct.BeginAddress:
            out[-1] = (out[-1][0], e.struct.EndAddress)
        else:
            out.append((e.struct.BeginAddress, e.struct.EndAddress))
    return out


def rip_refs(img, b, e):
    """(target, is_write) for every RIP-relative memory operand in [b, e)."""
    out = []
    for i in md.disasm(img[b:e], b):
        for k, op in enumerate(i.operands):
            if op.type == X86_OP_MEM and op.mem.base == X86_REG_RIP:
                write = k == 0 and i.mnemonic.startswith('mov') and len(i.operands) == 2
                out.append((i.address + i.size + op.mem.disp, write))
    return out


for path, (stamp, sound, pan, viewer, camyrot, play, playloop, laslot) in zip(paths, rows):
    pe = pefile.PE(str(root / path)); img = pe.get_memory_mapped_image()
    assert pe.FILE_HEADER.TimeDateStamp == stamp, path
    cam = cams[stamp]
    funcs = dict(functions(pe))
    assert img[sound:sound+len(prologues['SoundEffect'])] == prologues['SoundEffect'], (path, 'SoundEffect prologue', img[sound:sound+8].hex())
    assert img[pan:pan+len(prologues['GetPanVolume'])] == prologues['GetPanVolume'], (path, 'GetPanVolume prologue', img[pan:pan+8].hex())
    for f in (play, playloop):
        assert img[f:f+len(prologues['PlaySample'])] == prologues['PlaySample'], (path, 'play prologue', hex(f))
    se_calls = {i.operands[0].imm for i in md.disasm(img[sound:funcs[sound]], sound)
                if i.mnemonic == 'call' and i.operands and i.operands[0].type == 2}
    assert {play, playloop} <= se_calls, (path, 'SoundEffect does not call the play functions')
    se_all = {t for t, w in rip_refs(img, sound, funcs[sound])}
    assert {laslot + 16, laslot + 48*36 + 16} <= se_all, (path, 'LaSlot loop bounds not referenced')
    se = {t for t, w in rip_refs(img, sound, funcs[sound]) if not w}
    assert {viewer, viewer+4, viewer+8, camyrot} <= se, (path, 'SoundEffect refs')
    pv = {t for t, w in rip_refs(img, pan, funcs[pan]) if not w}
    assert {cam, cam+4, cam+8, camyrot} <= pv, (path, 'GetPanVolume refs')
    readers = {b for b, e in functions(pe) for t, w in rip_refs(img, b, e) if t == camyrot and not w}
    assert {sound, pan} <= readers, (path, 'CamYRot readers', [hex(r) for r in readers])
    # Other readers (TR5: TriggerCoinGlow, DrawGasCloud) must not be reachable
    # by a direct call from inside the swap.
    calls = {i.operands[0].imm for b in (sound, pan) for i in md.disasm(img[b:funcs[b]], b)
             if i.mnemonic in ('call', 'jmp') and i.operands and i.operands[0].type == 2}
    assert not (readers - {sound, pan}) & calls, (path, 'swap reaches another CamYRot reader')
    if path.startswith('PDB'):
        out = subprocess.run([sys.executable, str(root/'tools/pdbdump.py'), str(root/path),
                              'SoundEffect', 'GetPanVolume', 'phd_Viewer', 'CamYRot',
                              'S_SoundPlaySample', 'LaSlot'],
                             capture_output=True, text=True).stdout
        names = {l.split()[-1]: int(l.split()[0], 16) for l in out.splitlines() if l.startswith('0x')}
        assert (names['SoundEffect'], names['GetPanVolume'], names['phd_Viewer'], names['CamYRot'],
                names['S_SoundPlaySample'], names['S_SoundPlaySampleLooped'], names['LaSlot']) == \
            (sound, pan, viewer, camyrot, play, playloop, laslot), (path, names)
    print(f'PASS: {path} (0x{stamp:08X}): SoundEffect 0x{sound:X}, GetPanVolume 0x{pan:X}, '
          f'phd_Viewer 0x{viewer:X}, CamYRot 0x{camyrot:X}')
