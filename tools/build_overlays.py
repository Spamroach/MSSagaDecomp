"""Relocate the shipping SNR1 overlays at the addresses the game's DLL allocator gives them and wrap
each image in a minimal PS2 EE ELF (PT_LOAD + sections + .symtab) for Ghidra / PS2Recomp.

Load model (see NOTES.md, "Overlay load model"):
  * dll_buf = 0x516A00..0x726A00, first-fit allocator, 0x80-byte block header, sizes rounded to 0x80.
  * GAME_Main loads exactly one top-level module into an empty heap -> base 0x516A80.
  * bmap/fmap/tmap additionally load sub_dll right after themselves.
  * Imports resolve against the main ELF exports and the co-resident module; anything else stays 0.

Usage: py -P -E tools/build_overlays.py <decompressed dll dir> <main_symbols.txt> <out dir>
"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import snr1  # noqa: E402

DLL_BUF = 0x516A00
DLL_BUF_END = DLL_BUF + 0x210000
BLOCK_HDR = 0x80
TOP_LEVEL = ['title', 'staff', 'bmap', 'fmap', 'sento', 'tmap', 'emov']
LOADS_SUB = ['bmap', 'fmap', 'tmap']
UNUSED = ['haichi', 'stest', 'sound']  # not in dll_fileInfo: debug/test modules, never loaded


def align(x, a):
    return (x + a - 1) & ~(a - 1)


def exports(mod, base):
    return {s['name']: (s['value'] + base if s['type'] != 4 else s['value'])
            for s in mod.syms if s['type'] in (2, 3, 4) and s['name']}


def _function_end(d, off):
    """Offset just past the first `jr $ra` + delay slot at or after `off`."""
    while off + 8 <= len(d):
        if struct.unpack_from('<I', d, off)[0] == 0x03E00008:  # jr $ra
            return off + 8
        off += 4
    return off


def code_extent(mod):
    """[start, end) of the code region. Starts at 0x100 and must cover every jal/hi/lo relocation site
    and every module-internal jal target (leaf helpers such as libgcc __muldi3 carry no relocations
    themselves, so sites alone miss them). The end is extended to the function's closing `jr $ra`."""
    d = mod.data
    end = max(o for o, info, _ in mod.relocs if info & 0xFF in (4, 5, 6)) + 4
    for off, info, addend in mod.relocs:
        if info & 0xFF == 4:
            s = mod.syms[info >> 8]
            if s['type'] in (0, 2, 3):
                end = max(end, s['value'] + addend + 4)
    for v in (mod.init, mod.unk1c):
        end = max(end, v + 4)
    return 0x100, align(_function_end(d, end - 4), 16)


def func_symbols(mod, base):
    """Exported symbols that are jal targets (or the init/ctor/dtor entries) -> functions, rest -> objects."""
    jal_targets = set()
    for off, info, addend in mod.relocs:
        if info & 0xFF == 4:
            s = mod.syms[info >> 8]
            if s['type'] in (0, 2, 3):
                jal_targets.add(s['value'] + addend)
    lo, hi = code_extent(mod)
    out = []
    for s in mod.syms:
        if s['type'] not in (2, 3) or not s['name']:
            continue
        v = s['value']
        is_func = lo <= v < hi and (v in jal_targets or s['name'].startswith('__do_global') or v == mod.init)
        out.append((s['name'], base + v, is_func))
    return out


def write_elf(path, image, base, code, syms):
    """Minimal ET_EXEC MIPS (R5900) ELF: one PT_LOAD, sections .snr1hdr/.text/.data, .symtab/.strtab."""
    lo, hi = code
    shstr = b'\0.snr1hdr\0.text\0.data\0.symtab\0.strtab\0.shstrtab\0'
    sh_name = lambda n: shstr.index(n.encode() + b'\0')
    strtab = bytearray(b'\0')
    symtab = bytearray(16)  # null symbol
    for name, addr, is_func in sorted(syms, key=lambda x: x[1]):
        noff = len(strtab)
        strtab += name.encode('latin-1') + b'\0'
        shndx = 2 if lo <= addr - base < hi else 3
        info = (1 << 4) | (2 if is_func else 1)  # GLOBAL, FUNC/OBJECT
        symtab += struct.pack('<IIIBBH', noff, addr, 0, info, 0, shndx)
    data_off = 0x1000
    o_sym = data_off + align(len(image), 16)
    o_str = o_sym + len(symtab)
    o_shs = o_str + len(strtab)
    o_sh = align(o_shs + len(shstr), 16)
    secs = [
        (0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (sh_name('.snr1hdr'), 1, 0x2, base, data_off, lo, 0, 0, 16, 0),
        (sh_name('.text'), 1, 0x6, base + lo, data_off + lo, hi - lo, 0, 0, 16, 0),
        (sh_name('.data'), 1, 0x3, base + hi, data_off + hi, len(image) - hi, 0, 0, 16, 0),
        (sh_name('.symtab'), 2, 0, 0, o_sym, len(symtab), 5, 1, 4, 16),
        (sh_name('.strtab'), 3, 0, 0, o_str, len(strtab), 0, 0, 1, 0),
        (sh_name('.shstrtab'), 3, 0, 0, o_shs, len(shstr), 0, 0, 1, 0),
    ]
    entry = base + lo
    ehdr = struct.pack('<16sHHIIIIIHHHHHH', b'\x7fELF\x01\x01\x01' + bytes(9), 2, 8, 1, entry, 0x34, o_sh,
                       0x20924001, 0x34, 0x20, 1, 0x28, len(secs), 6)
    phdr = struct.pack('<8I', 1, data_off, base, base, len(image), len(image), 7, 0x10)
    out = bytearray(o_sh + 0x28 * len(secs))
    out[0:len(ehdr)] = ehdr
    out[0x34:0x34 + len(phdr)] = phdr
    out[data_off:data_off + len(image)] = image
    out[o_sym:o_sym + len(symtab)] = symtab
    out[o_str:o_str + len(strtab)] = strtab
    out[o_shs:o_shs + len(shstr)] = shstr
    for i, s in enumerate(secs):
        struct.pack_into('<10I', out, o_sh + 0x28 * i, *s)
    open(path, 'wb').write(out)


def main(dll_dir, main_syms_path, out_dir):
    os.makedirs(out_dir, exist_ok=True)
    main_syms = snr1.load_main_symbols(main_syms_path)
    mods = {n: snr1.Module(open(os.path.join(dll_dir, f'{n}_dll.bin'), 'rb').read()) for n in TOP_LEVEL + ['sub']}
    top_base = DLL_BUF + BLOCK_HDR
    layout = {'dll_buf': hex(DLL_BUF), 'dll_buf_end': hex(DLL_BUF_END), 'configs': []}

    def emit(name, mod, base, partner_exports, tag):
        imports = dict(main_syms)
        imports.update(partner_exports)
        image, missing, bad = mod.relocate(base, imports)
        if bad:
            raise RuntimeError(f'{tag}: failed relocs {bad}')
        code = code_extent(mod)
        write_elf(os.path.join(out_dir, f'{tag}.elf'), image, base, code, func_symbols(mod, base))
        open(os.path.join(out_dir, f'{tag}.bin'), 'wb').write(image)
        return {'module': name, 'file': f'{tag}.elf', 'base': hex(base), 'size': hex(mod.size),
                'text': [hex(base + code[0]), hex(base + code[1])], 'init': hex(base + mod.init),
                'unresolved_imports': sorted(missing)}

    for top in TOP_LEVEL:
        m = mods[top]
        entry = {'top': top, 'modules': []}
        if top in LOADS_SUB:
            sub_base = top_base + align(m.size, 0x80) + BLOCK_HDR
            assert sub_base + align(mods['sub'].size, 0x80) <= DLL_BUF_END
            entry['modules'].append(emit(top, m, top_base, exports(mods['sub'], sub_base), f'{top}@{top_base:08x}'))
            entry['modules'].append(emit('sub', mods['sub'], sub_base, exports(m, top_base),
                                         f'sub@{sub_base:08x}_with_{top}'))
        else:
            entry['modules'].append(emit(top, m, top_base, {}, f'{top}@{top_base:08x}'))
        layout['configs'].append(entry)
        for mm in entry['modules']:
            print(f"{entry['top']:6} {mm['module']:6} base={mm['base']} text={mm['text'][0]}..{mm['text'][1]} "
                  f"unresolved={len(mm['unresolved_imports'])}")
    layout['unused_modules'] = UNUSED
    json.dump(layout, open(os.path.join(out_dir, 'layout.json'), 'w'), indent=1)


if __name__ == '__main__':
    main(*sys.argv[1:4])
