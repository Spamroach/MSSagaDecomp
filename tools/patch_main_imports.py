"""Make the main ELF's calls into overlay modules work in recompiled code.

The main ELF imports 22 symbols from the SNR1 modules (TITLE_StartTitle, FMMF_FMapMainBoot, ...). Its
own SNR1 relocation table (.sndata, header +0x04/+0x08) lists the call sites: all R_MIPS_26 `jal`s
that read `jal 0` in the ELF and get patched *in guest RAM* by the SN loader when a module exporting
the symbol loads. Recompiled code baked in the constant target 0, so at exactly those sites rewrite
the generated dispatch to decode the live `jal` instruction from guest memory instead.

Usage: py -P -E tools/patch_main_imports.py <SLUS_212.70> <recomp/generated>   (idempotent)
"""
import os
import re
import struct
import sys

MARK = '/* mssaga: SNR1 import */'


def import_sites(elf):
    d = open(elf, 'rb').read()
    rd = lambda va, n: d[va - 0xFF000: va - 0xFF000 + n]  # single PT_LOAD: file offset = va - 0xFF000
    magic, pa, na, ps, ns = struct.unpack('<4s4I', rd(0x385080, 20))
    assert magic == b'SNR1'
    sites = []
    for i in range(na):
        off, info, addend = struct.unpack('<3I', rd(pa + 12 * i, 12))
        sym_name_ptr = struct.unpack('<I', rd(ps + 12 * (info >> 8), 4))[0]
        raw = rd(sym_name_ptr, 64)
        name = raw[:raw.index(b'\0')].decode()
        if info & 0xFF != 4:
            raise SystemExit(f'unsupported import reloc type {info & 0xFF} at 0x{off:x} ({name})')
        sites.append((off, name))
    return sites


def main(elf, gen):
    sites = import_sites(elf)
    files = [f for f in os.listdir(gen) if f.endswith('.cpp')]
    by_site = {s: 0 for s, _ in sites}
    for f in files:
        path = os.path.join(gen, f)
        src = open(path, encoding='utf-8').read()
        if 'jal         func_000000' not in src:
            continue
        changed = False
        for site, name in sites:
            S = f'0x{site:X}u'
            pat = re.compile(r'ctx->pc = 0x0u;(?P<mid>(?:\n[^\n]*){0,8}?)\n(?P<ind>\s*)if \(!runtime->dispatchGuestBranch\(rdram, ctx, 0x0u, ' + re.escape(S) + ',')
            live = f'((READ32({S}) & 0x3FFFFFFu) << 2)'
            repl = (lambda m, live=live, S=S, name=name:
                    f'ctx->pc = {live}; {MARK[:-3]} {name} */' + m.group('mid') + '\n' + m.group('ind') +
                    f'if (!runtime->dispatchGuestBranch(rdram, ctx, ctx->pc, {S},')
            src, n = pat.subn(repl, src)
            if n:
                by_site[site] += n
                changed = True
        if changed:
            open(path, 'w', encoding='utf-8').write(src)
    already = 0
    for f in files:
        if MARK[:-3] in open(os.path.join(gen, f), encoding='utf-8').read():
            already += 1
    missing = [f'0x{s:x} {n}' for s, n in sites if by_site[s] == 0]
    print(f'SNR1 import sites: {len(sites)}, patched {sum(by_site.values())} dispatches in this pass; '
          f'{already} files carry the patch; sites with no new patch: {len(missing)}')
    return missing


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
