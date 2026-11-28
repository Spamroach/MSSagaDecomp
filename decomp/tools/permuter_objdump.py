"""Stand-in for `mips-linux-gnu-objdump -drz` for decomp-permuter (the ps2dev objdump does not run here).

Usage: py -3 tools/permuter_objdump.py FILE.o
Prints .text of a relocatable EE object in the line format decomp-permuter parses:
    <offset>:\t<raw word>\t<mnemonic>\t<operands>
    \t\t\t<offset>: R_MIPS_xx\t<symbol>
Symbols that only exist inside one object (section symbols, compiler labels, splat's D_/jtbl_ names of
function-owned strings and tables) are printed as their kind, so the two sides do not differ by name.
"""
import re
import struct
import sys

import rabbitizer as R
from elftools.elf.elffile import ELFFile

RELOC = {2: 'R_MIPS_32', 4: 'R_MIPS_26', 5: 'R_MIPS_HI16', 6: 'R_MIPS_LO16', 7: 'R_MIPS_GPREL16'}


def main():
    path = sys.argv[-1]
    e = ELFFile(open(path, 'rb'))
    text = e.get_section_by_name('.text')
    data = text.data()
    idx = [i for i, s in enumerate(e.iter_sections()) if s.name == '.text'][0]
    symtab = e.get_section_by_name('.symtab')
    relocs = {}
    for s in e.iter_sections():
        if s['sh_type'] == 'SHT_REL' and s['sh_info'] == idx:
            for r in s.iter_relocations():
                sym = symtab.get_symbol(r['r_info_sym'])
                name = sym.name
                if sym['st_info']['type'] == 'STT_SECTION' or not name:
                    sec = e.get_section(sym['st_shndx']).name if isinstance(sym['st_shndx'], int) else 'abs'
                    name = sec
                elif name.startswith('$L') or name.startswith('.L'):
                    name = '.local'
                relocs.setdefault(r['r_offset'], []).append((RELOC.get(r['r_info_type'], 'R_MIPS_NONE'), name))
    print(f'{path}:     file format elf32-littlemips')
    for off in range(0, len(data) - 3, 4):
        w = struct.unpack_from('<I', data, off)[0]
        ins = R.Instruction(w, vram=off, category=R.InstrCategory.R5900)
        s = ins.disassemble()
        parts = s.split(None, 1)
        mn = parts[0]
        args = parts[1] if len(parts) > 1 else ''
        args = re.sub(r',\s+', ',', args).replace('$', '')
        if off in relocs:
            # the immediate of a relocated instruction is the addend only
            if mn in ('jal', 'j'):
                args = '0'
        print(f'{off:4x}:\t{w:08x} \t{mn}\t{args}')
        for typ, name in relocs.get(off, []):
            print(f'\t\t\t{off:x}: {typ}\t{name}')


if __name__ == '__main__':
    main()
