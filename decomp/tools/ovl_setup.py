"""Set up the decompilation of one overlay module: split it with splat and prepare its unit.

Usage (from decomp/):  py -3 tools/ovl_setup.py NAME        (title, staff, emov, sub, sento, bmap, fmap, tmap)

Input: ../extracted/overlays/NAME@<base>.bin/.elf (the module relocated at its load address; the ELF's
symbol table has the module's exported names). Output, under ovl/NAME/:
  config/symbol_addrs.txt   exported names (functions typed by being inside .text)
  config/text_range.txt     start and end address of the code
  NAME.yaml                 splat config (code = one C unit, the rest is data)
  asm/, src/NAME.c          splat's output: one INCLUDE_ASM per function
  include/NAME_decls.h      the module's shared declarations (empty; maintained by merge.py --module NAME)
Then it runs tools/postsplit.py for the module. Existing src/NAME.c and include/NAME_decls.h are kept.
"""
import glob
import os
import subprocess
import sys

from elftools.elf.elffile import ELFFile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    name = sys.argv[1]
    elfs = sorted(glob.glob(os.path.join(ROOT, '..', 'extracted', 'overlays', name + '@*.elf')))
    if not elfs:
        sys.exit(f'no ../extracted/overlays/{name}@*.elf')
    elf_path = elfs[0]
    bin_path = elf_path[:-4] + '.bin'
    base = int(os.path.basename(elf_path).split('@')[1][:8], 16)
    e = ELFFile(open(elf_path, 'rb'))
    text, data = e.get_section_by_name('.text'), e.get_section_by_name('.data')
    t0, t1 = text['sh_addr'], text['sh_addr'] + text['sh_size']
    d0 = data['sh_addr']
    size = os.path.getsize(bin_path)
    d = os.path.join(ROOT, 'ovl', name)
    for sub in ('config', 'src', 'include', 'work'):
        os.makedirs(os.path.join(d, sub), exist_ok=True)
    open(os.path.join(d, 'config', 'text_range.txt'), 'w').write(f'0x{t0:08X} 0x{t1:08X}\n')
    lines, seen = [], set()
    for s in e.get_section_by_name('.symtab').iter_symbols():
        a = s['st_value']
        if not s.name or s['st_shndx'] == 'SHN_UNDEF' or s.name in seen:
            continue
        seen.add(s.name)
        lines.append(f'{s.name} = 0x{a:08X};' + (' // type:func' if t0 <= a < t1 else ''))
    open(os.path.join(d, 'config', 'symbol_addrs.txt'), 'w').write('\n'.join(lines) + '\n')
    rel_bin = os.path.relpath(bin_path, ROOT).replace(os.sep, '/')
    yaml = f'''# splat config for the MS Saga overlay module "{name}". Written by tools/ovl_setup.py.
name: MS Saga overlay {name}
options:
  basename: {name}
  target_path: {rel_bin}
  base_path: ../..
  platform: ps2
  compiler: EEGCC
  asm_path: ovl/{name}/asm
  src_path: ovl/{name}/src
  build_path: build
  ld_script_path: build/{name}.ld
  symbol_addrs_path:
    - ovl/{name}/config/symbol_addrs.txt
    - config/symbol_addrs.txt
  undefined_funcs_auto_path: ovl/{name}/config/undefined_funcs_auto.txt
  undefined_syms_auto_path: ovl/{name}/config/undefined_syms_auto.txt
  find_file_boundaries: False
  create_c_files: True
  section_order: [".text", ".data", ".rodata", ".bss"]
  disasm_unknown: True
  named_regs_for_c_funcs: False
  generate_asm_macros_files: False
segments:
  - [0x0, bin, {name}_snr1hdr]
  - name: {name}
    type: code
    start: 0x{t0 - base:X}
    vram: 0x{t0:08X}
    subsegments:
      - [0x{t0 - base:X}, c, {name}]
      - [0x{d0 - base:X}, data, {name}_data]
  - [0x{size:X}]
'''
    ypath = os.path.join(d, name + '.yaml')
    open(ypath, 'w').write(yaml)
    r = subprocess.run([sys.executable, '-m', 'splat', 'split', os.path.relpath(ypath, ROOT)], cwd=ROOT,
                       capture_output=True, text=True)
    print((r.stdout + r.stderr)[-1500:])
    if r.returncode != 0:
        sys.exit('splat failed')
    hdr = os.path.join(d, 'include', name + '_decls.h')
    if not os.path.exists(hdr):
        g = (name + '_decls_h').upper()
        open(hdr, 'w').write(f'#ifndef {g}\n#define {g}\n\n#include "game_decls.h"\n\n/* BEGIN */\n/* END */\n\n#endif\n')
    env = dict(os.environ, MSSAGA_MODULE=name)
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'postsplit.py')], cwd=ROOT, env=env,
                       capture_output=True, text=True)
    print(r.stdout + r.stderr)


if __name__ == '__main__':
    main()
