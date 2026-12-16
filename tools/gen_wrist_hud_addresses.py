# gen_wrist_hud_addresses.py -- the hand-HUD address table for every supported
# tomb4/5.dll, written to src\WristHudAddresses.inl.
#
#   python tools\gen_wrist_hud_addresses.py
#
# The PDB build's values come from its PDB by name; the retail build's are carried
# across with port_addresses.py's structural matcher. Every row is then checked on
# its own bytes: the call chain each hook relies on must be present, the two ammo
# call sites must be calls to AddString (the second loading ammo_change_buffer),
# and each hook's stolen window must be whole, RIP-free, non-branching
# instructions. The runtime compares the first SIG bytes of every hooked function
# against the row and refuses the row on any mismatch.
import os, subprocess, sys

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import port_addresses as pa  # noqa: E402

GAMES = ['tomb4.dll', 'tomb5.dll']
BUILDS = [('PDB', 'PDB build'), ('retail', 'retail')]
# Hooked, in the order of the table's columns.
# DrawHealthBar, not S_DrawHealthBar: the latter opens with a RIP-relative load,
# and the former reaches it (and S_DrawHealthBar2) by tail jump.
# AddString is not hooked here: VRNativeMenu already hooks it and reports the
# caller to WristHudAddString.
FUNCS = ['DrawHealthBar', 'S_CmdBegin', 'S_AddQuad', 'ProcessString']
# Resolved only to check the call chain.
CHAIN_FUNCS = ['AddString', 'DrawGameInfo', 'DrawBar_HD', 'DrawBar_OG', 'DrawChar',
               'get_current_ammo_pointer', 'S_DrawHealthBar']
DATA = ['health_bar_timer']
CHAIN_DATA = ['ammo_change_buffer']
SIG = 12
md = Cs(CS_ARCH_X86, CS_MODE_64)


def pdb_symbols(dll):
    out = subprocess.run([sys.executable, os.path.join(HERE, 'pdbdump.py'), dll],
                         capture_output=True, text=True, check=True).stdout
    syms = {}
    for line in out.splitlines():
        if line.startswith('0x'):
            p = line.split(None, 3)
            if len(p) == 4:
                syms.setdefault(p[3].strip(), int(p[0], 16))
    return syms


class Pe:
    """Image bytes plus every function's instructions across its chained
    unwind chunks (MSVC splits functions; a chained entry names its parent)."""
    def __init__(self, path):
        pe = pefile.PE(path)
        self.stamp = pe.FILE_HEADER.TimeDateStamp
        self.data = pe.get_memory_mapped_image()
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.parent, self.end = {}, {}
        for e in pe.DIRECTORY_ENTRY_EXCEPTION:
            u = e.unwindinfo
            b = e.struct.BeginAddress
            self.parent[b] = u.FunctionEntry if (u and u.Flags & 4) else b
            self.end[b] = e.struct.EndAddress

    def root(self, b):
        for _ in range(64):
            if self.parent.get(b, b) == b:
                return b
            b = self.parent[b]
        raise SystemExit('unwind chain loop at 0x%X' % b)

    def body(self, rva):
        ins = []
        for b in sorted(k for k in self.parent if self.root(k) == rva):
            ins += list(md.disasm(bytes(self.data[b:self.end[b]]), b))
        if not ins:
            raise SystemExit('no function at 0x%X' % rva)
        return ins

    def calls(self, rva):
        return {int(i.op_str, 16) for i in self.body(rva)
                if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x')}

    def stolen(self, rva):
        n = 0
        for i in md.disasm(bytes(self.data[rva:rva + 32]), rva):
            if 'rip' in i.op_str or i.mnemonic.startswith(('j', 'call', 'loop', 'ret')):
                raise SystemExit('0x%X: %s %s in the stolen window' % (rva, i.mnemonic, i.op_str))
            n += i.size
            if n >= 5:
                return n
        raise SystemExit('0x%X: could not decode a prologue' % rva)


def ammo_sites(pe, a):
    """(count site, change site): the call AddString instructions in DrawGameInfo
    that queue the ammo count and the '+N' pickup message."""
    body = pe.body(a['DrawGameInfo'])
    count = change = None
    seen_ammo = False
    for k, i in enumerate(body):
        if i.mnemonic != 'call' or not i.op_str.startswith('0x'):
            continue
        t = int(i.op_str, 16)
        if t == a['get_current_ammo_pointer']:
            seen_ammo = True
        elif t == a['AddString']:
            if seen_ammo and count is None:
                count = i.address
            # lea r9, [rip + ammo_change_buffer] among the argument setup
            for j in body[max(0, k - 8):k]:
                if j.mnemonic == 'lea' and j.op_str.startswith('r9, [rip'):
                    disp = int(j.op_str.split('+')[1].strip(' ]'), 16)
                    if j.address + j.size + disp == a['ammo_change_buffer']:
                        change = i.address
    return count, change


def check(pe, a, label):
    def need(caller, callee):
        if a[callee] not in pe.calls(a[caller]):
            raise SystemExit('%s: %s does not call %s' % (label, caller, callee))
    need('DrawHealthBar', 'S_DrawHealthBar')
    need('S_DrawHealthBar', 'DrawBar_HD')
    need('S_DrawHealthBar', 'DrawBar_OG')
    need('DrawBar_HD', 'S_CmdBegin')
    need('DrawBar_OG', 'S_CmdBegin')
    need('ProcessString', 'DrawChar')
    need('DrawChar', 'S_CmdBegin')
    need('DrawChar', 'S_AddQuad')
    if not any(('rip' in i.op_str) and
               i.address + i.size + int(i.op_str.split('rip + ')[1].split(']')[0], 16)
               == a['health_bar_timer']
               for i in pe.body(a['DrawHealthBar']) if 'rip + ' in i.op_str):
        raise SystemExit('%s: DrawHealthBar does not use health_bar_timer' % label)
    count, change = ammo_sites(pe, a)
    if count is None or change is None or count == change:
        raise SystemExit('%s: ammo AddString call sites not found (%r, %r)' % (label, count, change))
    return count, change


def main():
    rows = []
    for game in GAMES:
        ref_path = os.path.join(ROOT, 'PDB', game)
        syms = pdb_symbols(ref_path)
        ref = Pe(ref_path)
        stock = {n: syms[n] for n in FUNCS + CHAIN_FUNCS + DATA + CHAIN_DATA}
        stock_sites = check(ref, stock, 'PDB ' + game)
        matcher = None
        for folder, label in BUILDS:
            path = os.path.join(ROOT, folder, game)
            pe = ref if folder == 'PDB' else Pe(path)
            if folder == 'PDB':
                a, sites = stock, stock_sites
            else:
                if matcher is None:
                    matcher = pa.Matcher(pa.Image(ref_path), pa.Image(path))
                a = {}
                for n in FUNCS + CHAIN_FUNCS:
                    r, why = matcher.code(stock[n])
                    if r is None and stock[n] not in ref.parent:
                        # A leaf with no unwind entry: placed by its call sites.
                        r, why = matcher.data(stock[n])
                        if r is not None and 'dissent' in why:
                            r = None
                    if r is None:
                        raise SystemExit('%s %s %s: %s' % (label, game, n, why))
                    if pe.root(r) != r:
                        raise SystemExit('%s %s %s: 0x%X is not a function start (%s)'
                                         % (label, game, n, r, why))
                    a[n] = r
                for n in DATA + CHAIN_DATA:
                    r, why = matcher.data(stock[n])
                    if r is None or 'dissent' in why:
                        raise SystemExit('%s %s %s: %s' % (label, game, n, why))
                    a[n] = r
                sites = check(pe, a, '%s %s' % (label, game))
                # The ported call sites must be where the matcher puts the PDB ones.
                for s_ref, s_new in zip(stock_sites, sites):
                    r, why = matcher.code(s_ref)
                    if r != s_new:
                        raise SystemExit('%s %s: ammo call site 0x%X maps to %r, found 0x%X'
                                         % (label, game, s_ref, r, s_new))
            steal = [pe.stolen(a[f]) for f in FUNCS]
            sigs = [bytes(pe.data[a[f]:a[f] + SIG]) for f in FUNCS]
            for s in sites:
                ins = next(md.disasm(bytes(pe.data[s:s + 16]), s))
                if ins.mnemonic != 'call' or ins.size != 5:
                    raise SystemExit('%s %s: 0x%X is not a 5-byte call' % (label, game, s))
            returns = [s + 5 for s in sites]
            rows.append((pe.stamp, game, label, a, steal, sigs, returns))
            print('  %s %s 0x%08X ok' % (label, game, pe.stamp), file=sys.stderr)

    def b(s):
        return '{' + ','.join('0x%02X' % x for x in s) + '}'

    lines = ['// Generated by tools/gen_wrist_hud_addresses.py -- do not edit by hand.',
             '// timestamp, then the RVAs of ' + ', '.join(FUNCS + DATA) + ',',
             '// the return addresses of the ammo count and ammo change AddString calls,',
             '// then, per hooked function, the bytes its hook steals and its first %d bytes.' % SIG,
             'constexpr WristHudDll kWristHudDlls[]={']
    for stamp, game, label, a, steal, sigs, returns in rows:
        lines.append('    {0x%08X,{%s},{%s},{%s},  // %s, %s'
                     % (stamp, ','.join('0x%X' % a[n] for n in FUNCS),
                        ','.join('0x%X' % a[n] for n in DATA),
                        ','.join('0x%X' % r for r in returns), game, label))
        lines.append('     {%s},{%s}},' % (','.join(str(n) for n in steal),
                                          ','.join(b(s) for s in sigs)))
    lines.append('};')
    path = os.path.join(ROOT, 'src', 'WristHudAddresses.inl')
    with open(path, 'w', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    print('wrote %s (%d rows)' % (path, len(rows)))


if __name__ == '__main__':
    main()
