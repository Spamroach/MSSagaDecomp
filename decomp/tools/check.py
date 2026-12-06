"""Matching check for the MS Saga decompilation.

Usage (from decomp/):
    py -3 tools/check.py                 # build src/*.c, verify the whole game segment, print progress
    py -3 tools/check.py --func NAME     # build, then show an instruction diff of one function
    py -3 tools/check.py --module bmap --stage-object X.o   # check a separately compiled SDK object
    py -3 tools/check.py --file X.c      # only build/verify one source file (fast, for one function)
    py -3 tools/check.py --stage X.c --dump   # also keep gcc's RTL dumps (register allocation, scheduling)

How it verifies: every source file is compiled with the original compiler (ee-gcc 2.95.3 SN BUILD 1.36,
-O2 -G0); functions not decompiled yet come from splat's assembly through INCLUDE_ASM. The object's
relocations are then applied the way the linker would (symbol addresses from config/symbol_addrs.txt and
the address-suffixed names splat generates; the object's own sections are placed at the address the
original code implies, which must be consistent for every reference). The result must equal the
original executable byte for byte over each function. A function counts as decompiled when it is
defined by C code (no `<name>.NON_MATCHING` marker from splat's asm).
"""
import os
import re
import struct
import subprocess
import tempfile
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import shortloop
import module as MOD

import rabbitizer as R
from elftools.elf.elffile import ELFFile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
GAME_ELF = os.path.join(ROOT, '..', 'disc_extracted', 'SLUS_212.70')
SN = os.path.join(ROOT, '..', 'external', 'decomp', 'compilers', 'ee-gcc2.95.3-136')
CC = os.path.join(SN, 'bin', 'ee-gcc.exe')
AS = os.path.join(SN, 'lib', 'gcc-lib', 'ee', '2.95.3', 'Ps2EeAs.exe')   # SN's assembler: inserts the
# COP1 hazard nops (mtc1 -> dependent FPU op) the original code has; the GNU as.exe next to it does not.
CFLAGS = ['-S', '-O2', '-G0'] + ['-I' + d for d in MOD.INCLUDES] + ['-I.']
ASFLAGS = ['-G0']
GP = 0x003D0870

# Source files of the main executable and the address range each one covers (in link order).
UNITS = [
    (MOD.SRC, MOD.TEXT[0], MOD.TEXT[1]),
]
# libgcc objects use EE-GCC 2.9 and the GNU assembler. Addresses are the
# linked object boundaries, independent of the size of our compiled sources.
LIBGCC_LAYOUT = {
    'bmap': [('runtime.c', 0x00583450), ('dp.c', 0x00583578),
             ('fp.c', 0x00584270), ('muldi3.c', 0x00584E50)],
    'fmap': [('runtime.c', 0x00574480), ('dp.c', 0x005745A8),
             ('fp.c', 0x005752A0), ('muldi3.c', 0x00575E80)],
    'tmap': [('runtime.c', 0x005806D0), ('dp.c', 0x005807F8),
             ('fp.c', 0x005814F0), ('muldi3.c', 0x005820D0)],
    'staff': [('runtime.c', 0x005180C0), ('dp.c', 0x005181E8),
              ('fp.c', 0x00518EE0), ('muldi3.c', 0x00519AC0)],
    'emov': [('runtime.c', 0x00524110)],
    'sub': [('runtime.c', 0x006A4BA0), ('dp.c', 0x006A4CC8),
            ('fp.c', 0x006A59C0), ('muldi3.c', 0x006A65A0)],
    'sento': [('runtime.c', 0x0058E288), ('dp.c', 0x0058E3B0),
              ('fp.c', 0x0058F0A8), ('muldi3.c', 0x0058FC88)],
    'title': [('runtime.c', 0x0052D190), ('dp.c', 0x0052D2B8),
              ('fp.c', 0x0052DFB0), ('muldi3.c', 0x0052EB90)],
}
VU0_LAYOUT = {'bmap': 0x00584EB0, 'fmap': 0x00575EE0, 'tmap': 0x00582130}
vu0_src = f'ovl/{MOD.NAME}/src/vu0.c' if MOD.NAME in VU0_LAYOUT else None
libgcc_units = {f'ovl/{MOD.NAME}/src/{name}': start
                for name, start in LIBGCC_LAYOUT.get(MOD.NAME, [])}
if libgcc_units:
    starts = [(MOD.SRC, MOD.TEXT[0]), *libgcc_units.items()]
    if vu0_src:
        starts.append((vu0_src, VU0_LAYOUT[MOD.NAME]))
    ends = [start for _, start in starts[1:]] + [MOD.TEXT[1]]
    UNITS = [(src, start, end) for (src, start), end in zip(starts, ends)]

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 = 2, 4, 5, 6, 7


class Game:
    def read(self, va, n):
        return MOD.read_image(va, n)


def load_symbols():
    syms = {}
    for cfg in MOD.CONFIG:                   # the module's own names win over the main executable's
        for name in ('symbol_addrs.txt', 'undefined_funcs_auto.txt', 'undefined_syms_auto.txt'):
            p = os.path.join(ROOT, cfg, name)
            if os.path.exists(p):
                for line in open(p):
                    m = re.match(r'\s*([A-Za-z_][\w.]*)\s*=\s*(0x[0-9A-Fa-f]+)', line)
                    if m:
                        syms.setdefault(m.group(1), int(m.group(2), 16))
    return syms


def suffix_addr(name):
    m = re.match(r'^(?:func|D|jtbl|lbl|L|B|data|sdata|rodata|bss|jlabel)_([0-9A-Fa-f]{8})$', name)
    return int(m.group(1), 16) if m else None


def asm_names(src):
    """Function labels (glabel/alabel) a C file still takes from splat's assembly through INCLUDE_ASM."""
    names = set()
    for folder, name in re.findall(r'INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*(\w+)\s*\)', open(os.path.join(ROOT, src)).read()):
        path = os.path.join(ROOT, folder, name + '.s')
        names.add(name)
        if os.path.exists(path):
            names.update(re.findall(r'^\s*[ga]label\s+(\S+)', open(path).read(), re.M))
    return names


def compile_unit(src):
    obj = os.path.join(ROOT, 'build', os.path.splitext(src)[0].replace('/', '_') + '.o')
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    if src in libgcc_units or src == vu0_src:
        compiler = os.path.join(ROOT, '..', 'external', 'decomp', 'compilers',
                                'ee-gcc2.9-991111', 'bin', 'ee-gcc.exe')
        if not os.path.isfile(compiler):
            raise SystemExit('Missing ee-gcc2.9-991111 for libgcc (see decomp/README.md)')
        if src == vu0_src:
            # The SDK matrix object uses 991111-01, which schedules the R5900 division hazards.
            external = os.path.abspath(os.path.join(ROOT, '..', 'external', 'decomp'))
            sdk = os.path.join(external, 'compilers', 'ee-gcc2.9-991111-01-dtls13010')
            python = os.path.join(external, 'sdk-python', 'Scripts', 'python.exe')
            if not os.path.isdir(sdk) or not os.path.isfile(python):
                raise SystemExit('Missing VU0 SDK compiler or Python environment (see decomp/README.md)')
            with tempfile.TemporaryDirectory(dir=os.path.dirname(obj)) as tmp:
                subprocess.run([compiler, '-E', '-Iinclude', src, '-o', os.path.join(tmp, 'unit.i')],
                               cwd=ROOT, check=True)
                subprocess.run([python, os.path.join(HERE, 'sdk_cc1.py'), sdk, tmp], check=True)
                subprocess.run([compiler, '-c', os.path.join(tmp, 'unit.s'), '-o', obj], cwd=ROOT, check=True)
        else:
            subprocess.run([compiler, '-O2', '-G0', '-Iinclude', '-c', src, '-o', obj], cwd=ROOT, check=True)
        return obj
    asm = obj[:-2] + '.s'
    r = subprocess.run([CC] + CFLAGS + [src, '-o', asm], cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f'compile failed: {src}')
    if r.stderr.strip():
        sys.stderr.write(r.stderr)
    if os.path.exists(obj):
        os.remove(obj)
    text = open(asm).read()
    open(asm, 'w').write(shortloop.fix(text))
    r = subprocess.run([AS, '--stdout'] + ASFLAGS + ['-o', obj, asm], cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0 or not os.path.exists(obj):
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f'assembly failed: {src} (Ps2EeAs exit {r.returncode}; its messages are above, if any)')
    return obj


class Linked:
    """One object with its relocations applied against the original layout."""

    def __init__(self, obj, text_base, syms, game, asm=()):
        self.f = open(obj, 'rb')
        self.e = ELFFile(self.f)
        self.syms, self.game = syms, game
        self.secs = {i: s for i, s in enumerate(self.e.iter_sections())}
        self.symtab = self.e.get_section_by_name('.symtab')
        self.text_idx = [i for i, s in self.secs.items() if s.name == '.text'][0]
        self.base = {self.text_idx: text_base}
        self.anchors = {}    # data section -> {offset in the section: address the original code uses}
        self.errors = []
        self.funcs = []      # (name, value, size, is_c)
        nonmatch = set(asm)
        for s in self.symtab.iter_symbols():
            if s.name.endswith('.NON_MATCHING'):
                nonmatch.add(s.name[:-len('.NON_MATCHING')])
        for s in self.symtab.iter_symbols():
            if s['st_info']['type'] == 'STT_FUNC' and s['st_shndx'] == self.text_idx:
                self.funcs.append((s.name, s['st_value'], s['st_size'], s.name not in nonmatch))
        self.funcs.sort(key=lambda t: t[1])
        # Ps2EeAs cannot take .size in the converted asm, so a size of 0 means "up to the next function".
        text_len = self.secs[self.text_idx]['sh_size']
        starts = sorted(set(v for _, v, _, _ in self.funcs)) + [text_len]
        fixed = []
        for n, v, size, is_c in self.funcs:
            if size == 0:
                size = next(x for x in starts if x > v) - v if v < text_len else 0
            fixed.append((n, v, size, is_c))
        self.funcs = fixed
        self.image = {i: bytearray(s.data()) for i, s in self.secs.items()
                      if s['sh_type'] == 'SHT_PROGBITS' and s['sh_flags'] & 2}
        self._relocate()

    def sym_addr(self, sym, section_hint_value=None):
        """Address of a relocation's symbol, or None if it is an object section not placed yet."""
        shndx = sym['st_shndx']
        if sym['st_info']['type'] == 'STT_SECTION' or (shndx not in ('SHN_UNDEF', 'SHN_ABS') and sym.name in ('', None)):
            return ('section', shndx)
        if shndx == 'SHN_UNDEF':
            name = sym.name
            if name in self.syms:
                return self.syms[name]
            a = suffix_addr(name)
            if a is None:
                self.errors.append(f'unknown symbol address: {name}')
                return 0
            return a
        if shndx == 'SHN_ABS':
            return sym['st_value']
        return ('section', shndx, sym['st_value'])

    def resolve(self, target, addend_known, addend=0):
        """target from sym_addr; addend_known = the symbol value the original code implies.

        The object's data sections (.rodata, .data, ...) are not contiguous in the original while other
        functions of the unit are still assembly, so they are placed piece by piece: every reference
        from the code anchors that offset of the section at the address the original instruction uses.
        check_sections() then compares each piece with the original bytes at its address."""
        if isinstance(target, int):
            return target
        shndx = target[1]
        extra = target[2] if len(target) > 2 else 0
        if shndx == self.text_idx:
            return self.base[shndx] + extra
        if addend_known is None:
            return None
        self.anchors.setdefault(shndx, {})[extra + addend] = (addend_known + addend) & 0xFFFFFFFF
        return addend_known

    def place_of(self, shndx, off):
        """Original address of an offset of a section (None if nothing placed it yet)."""
        if shndx in self.base:
            return self.base[shndx] + off
        anchors = self.anchors.get(shndx)
        if not anchors:
            return None
        below = [o for o in anchors if o <= off]
        o = max(below) if below else min(anchors)
        return anchors[o] + off - o

    def _relocate(self):
        for rs in sorted(self.e.iter_sections(), key=lambda s: s["sh_type"] == "SHT_REL" and s["sh_info"] != self.text_idx):
            if rs['sh_type'] != 'SHT_REL':
                continue
            tgt = rs['sh_info']
            if tgt not in self.image:
                continue
            relocs = list(rs.iter_relocations())   # table order: the assembler emits each HI16 before its LO16
            read32 = lambda o: struct.unpack('<I', self.game.read(self.place_of(tgt, o), 4) or b'\0\0\0\0')[0]
            pending_hi = []
            last_hi = {}
            for r in relocs:
                off, typ = r['r_offset'], r['r_info_type']
                sym = self.symtab.get_symbol(r['r_info_sym'])
                img = self.image[tgt]
                word = struct.unpack_from('<I', img, off)[0]
                place = self.place_of(tgt, 0)
                orig = None
                if place is not None:
                    orig = read32(off)
                t = self.sym_addr(sym)
                if typ == R_MIPS_26:
                    a = (word & 0x03FFFFFF) << 2
                    implied = None
                    if orig is not None:
                        implied = (((place + off + 4) & 0xF0000000) | ((orig & 0x03FFFFFF) << 2)) - a
                    s = self.resolve(t, implied, a)
                    if s is None:
                        continue
                    v = ((s + a) >> 2) & 0x03FFFFFF
                    struct.pack_into('<I', img, off, (word & 0xFC000000) | v)
                elif typ == R_MIPS_HI16:
                    pending_hi.append((off, t, word))
                elif typ == R_MIPS_LO16:
                    lo = word & 0xFFFF
                    lo_s = lo - 0x10000 if lo & 0x8000 else lo
                    # A HI16 pairs with the next LO16 of the same symbol; later LO16s of that symbol
                    # (the compiler reuses one lui for several accesses) use the same HI16 addend.
                    his = [h for h in pending_hi if h[1] == t]
                    ref = his[0] if his else last_hi.get(repr(t))
                    hi_word = ref[2] if ref else 0
                    a = ((hi_word & 0xFFFF) << 16) + lo_s if ref else lo_s
                    if his:
                        last_hi[repr(t)] = his[0]
                    implied = None
                    if orig is not None and ref:
                        ohi = read32(ref[0])
                        olo = orig & 0xFFFF
                        implied = ((ohi & 0xFFFF) << 16) + (olo - 0x10000 if olo & 0x8000 else olo) - a
                    s = self.resolve(t, implied, a)
                    if s is None:
                        continue
                    v = (s + a) & 0xFFFFFFFF
                    struct.pack_into('<I', img, off, (word & 0xFFFF0000) | (v & 0xFFFF))
                    for h in his:
                        hv = ((v + 0x8000) >> 16) & 0xFFFF
                        struct.pack_into('<I', img, h[0], (h[2] & 0xFFFF0000) | hv)
                    pending_hi = [h for h in pending_hi if h not in his]
                elif typ == R_MIPS_GPREL16:
                    imm = word & 0xFFFF
                    a = imm - 0x10000 if imm & 0x8000 else imm
                    implied = None
                    if orig is not None:
                        oi = orig & 0xFFFF
                        implied = GP + (oi - 0x10000 if oi & 0x8000 else oi) - a
                    s = self.resolve(t, implied, a)
                    if s is None:
                        continue
                    struct.pack_into('<I', img, off, (word & 0xFFFF0000) | ((s + a - GP) & 0xFFFF))
                elif typ == R_MIPS_32:
                    implied = None
                    if orig is not None:
                        implied = orig - word
                    s = self.resolve(t, implied, word)
                    if s is None:
                        continue
                    struct.pack_into('<I', img, off, (s + word) & 0xFFFFFFFF)
                else:
                    self.errors.append(f'unhandled relocation type {typ} at {self.secs[tgt].name}+0x{off:x}')

    def check_sections(self):
        """Every placed piece of the object's data sections must equal the original bytes there."""
        bad = []
        for idx, anchors in sorted(self.anchors.items()):
            if idx not in self.image:
                continue
            mine = bytes(self.image[idx])
            offs = sorted(o for o in anchors if 0 <= o < len(mine))
            if not offs:
                continue
            pieces = [(0 if k == 0 else o, offs[k + 1] if k + 1 < len(offs) else len(mine), anchors[o] - (o if k == 0 else 0))
                      for k, o in enumerate(offs)]
            for k, (start, end, addr) in enumerate(pieces):
                data = mine[start:end]
                orig = self.game.read(addr, len(data)) or b''
                if orig == data:
                    continue
                # Alignment padding before the next piece is not in the original when that piece lives
                # elsewhere there (data of functions that are still assembly sits in between).
                contiguous = k + 1 < len(pieces) and pieces[k + 1][2] - addr == pieces[k + 1][0] - start
                diff = [x for x in range(len(data)) if x >= len(orig) or orig[x] != data[x]]
                if all(x >= len(data) - 15 and data[x] == 0 for x in diff):   # alignment zeros before the next piece
                    continue
                bad.append(f'{self.secs[idx].name}+0x{start + diff[0]:X} placed at 0x{addr + diff[0]:08X} differs '
                           f'(piece 0x{start:X}-0x{end:X})')
        return bad


def original_size(name):
    """Size of a not-yet-decompiled function in the original (splat's `nonmatching NAME, SIZE`)."""
    path = os.path.join(ROOT, MOD.ASM, name + '.s')
    if os.path.exists(path):
        m = re.search(r'nonmatching\s+\S+,\s*(0x[0-9A-Fa-f]+)', open(path).read())
        if m:
            return int(m.group(1), 16)
    return None


def _insns(data, addr):
    out = []
    for k in range(0, len(data) - 3, 4):
        w = struct.unpack_from('<I', data, k)[0]
        i = R.Instruction(w, addr + k, R.InstrCategory.R5900)
        text = i.disassemble()
        key = text
        if i.isBranch() or i.isJump():
            key = i.getOpcodeName()          # align branches by opcode only (their offsets shift)
        out.append((addr + k, text, data[k:k + 4], key))
    return out


def diff_func(lk, name):
    """Instruction diff, realigned after insertions/deletions. Left = this build, right = original.
    Markers: '!!' differs, '+ ' only in this build, '- ' only in the original."""
    import difflib
    for n, v, size, is_c in lk.funcs:
        if n != name:
            continue
        base = lk.base[lk.text_idx]
        mine = bytes(lk.image[lk.text_idx][v:v + size])
        osize = original_size(n) or size
        orig = lk.game.read(base + v, osize)
        A, B = _insns(mine, base + v), _insns(orig, base + v)
        sm = difflib.SequenceMatcher(a=[x[3] for x in A], b=[x[3] for x in B], autojunk=False)
        nbad = 0
        print(f'      {"this build":52}| original')
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == 'equal':
                for x, y in zip(A[i1:i2], B[j1:j2]):
                    same = x[2] == y[2]
                    nbad += not same
                    print(('    ' if same else '!!  ') + f'{y[0]:08X}  {x[1]:44} | {y[1]}')
                continue
            la, lb = A[i1:i2], B[j1:j2]
            for k in range(max(len(la), len(lb))):
                x = la[k] if k < len(la) else None
                y = lb[k] if k < len(lb) else None
                nbad += 1
                mark = '!!  ' if x and y else ('+   ' if x else '-   ')
                addr = (y or x)[0]
                print(mark + f'{addr:08X}  {(x[1] if x else ""):44} | {(y[1] if y else "")}')
        extra = ''
        if osize != size:
            extra = f'; this build is {size} bytes, the original {osize}'
        print(f'{name}: {nbad} instruction(s) differ ({"C" if is_c else "asm"}){extra}')
        return
    print(f'{name}: not found')


def func_addresses():
    """Original address of every function splat split out (name -> address), from the asm comments."""
    import glob
    out = {}
    for p in glob.glob(os.path.join(ROOT, MOD.ASM, '*.s')):
        text = open(p).read()
        for m in re.finditer(r'^\s*[ga]label\s+(\S+)\s*\n(?:\s*\.\S+[^\n]*\n|\s*\n)*\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ', text, re.M):
            out[m.group(1)] = int(m.group(2), 16)
    return out


def stage_form(path):
    """The staging file as it would be merged, written to build/stage_tmp/<pid>/ (returns that path).

    Declarations the shared header already has are dropped from the file. A declaration the file gives
    differently takes the place of the shared one (in a private copy of the header), and so does the
    definition of the file's own functions: that is what tools/merge.py tries when it merges the file.
    """
    import merge as M
    try:
        entries, code = M.parse_stage(os.path.join(ROOT, path))
    except ValueError:
        return path
    shared = M.read_decls()
    main = M.main_decls()                # an overlay cannot redeclare the main executable's names
    mine = {M.decl_name(s): s for s in entries}
    defined = set(M.defined_functions(code))
    header = [s for n, s in shared.items() if n not in defined]
    unit = set(M.defined_functions(open(M.GAME_C).read()))   # their prototypes stand
    over = [(n, s) for n, s in mine.items()
            if n in shared and n not in defined and n not in unit and n not in main
            and M.norm(s) != M.norm(shared[n])]
    header, tail = M.override(header, over)
    header += [s for s in entries if M.decl_name(s) not in shared and M.decl_name(s) not in main]     # write_decls orders by dependency
    own = []
    tmp = os.path.join(ROOT, 'build', 'stage_tmp', str(os.getpid()))
    os.makedirs(tmp, exist_ok=True)
    M.write_decls(header, os.path.join(tmp, MOD.DECLS_NAME))
    src = os.path.join(tmp, os.path.basename(path))
    body = '\n'.join(s if s.endswith(';') or s.startswith('#') else s + ';' for s in own)
    open(src, 'w').write(M.STAGE_HEAD + '/* decls */\n' + body
                         + '\n/* code */\n' + code)
    return os.path.relpath(src, ROOT).replace(os.sep, '/')


def dump_rtl(path):
    """Compile a staging file with the RTL dumps that explain register allocation and scheduling.

    Writes build/dump/<pid>/: NAME.s plus gcc's dumps (.jump .cse .loop .combine .sched .lreg .greg .sched2
    .jump2 ...). .lreg has reference counts and live lengths per pseudo, .greg the allocation order and
    which hard register each pseudo got."""
    src = os.path.join(ROOT, stage_form(path))
    out = os.path.join(ROOT, 'build', 'dump', str(os.getpid()))
    os.makedirs(out, exist_ok=True)
    flags = ['-S', '-O2', '-G0', '-da'] + ['-I' + os.path.join(ROOT, d) for d in MOD.INCLUDES] + ['-I' + ROOT]
    local = os.path.join(out, os.path.basename(src))
    with open(src) as f, open(local, 'w') as g:
        g.write(f.read())
    hdr = os.path.join(os.path.dirname(src), MOD.DECLS_NAME)
    if os.path.exists(hdr):
        with open(hdr) as f, open(os.path.join(out, MOD.DECLS_NAME), 'w') as g:
            g.write(f.read())
    r = subprocess.run([CC] + flags + [os.path.basename(local)], cwd=out, capture_output=True, text=True)
    sys.stderr.write(r.stderr)
    print('RTL dumps in ' + os.path.relpath(out, ROOT).replace(os.sep, '/') + '/: '
          + ' '.join(sorted(f for f in os.listdir(out) if not f.endswith('.h'))))


def stage(path, syms, game, show_diff, precompiled=False):
    """Check a standalone C file (one or more consecutive functions) against the original.

    The file is compiled on its own; its .text is placed at the original address of its first function.
    Prints MATCH/DIFF per function and returns True if every function and every placed data section match.
    """
    obj = path if precompiled else compile_unit(stage_form(path))
    addrs = func_addresses()
    for name, a in syms.items():
        addrs.setdefault(name, a)
    lk0 = Linked(obj, 0, syms, game)
    for n, _, _, _ in lk0.funcs:
        if n not in addrs and suffix_addr(n) is not None:
            addrs[n] = suffix_addr(n)
    if not lk0.funcs:
        print(f'{path}: no functions defined')
        return False
    first = lk0.funcs[0]
    if first[0] not in addrs and first[0] not in syms:
        print(f'{path}: unknown function {first[0]} (use the splat name or a name from config/symbol_addrs.txt)')
        return False
    base = addrs.get(first[0], syms.get(first[0])) - first[1]
    lk = Linked(obj, base, syms, game)
    ok = not lk.errors
    for e in sorted(set(lk.errors)):
        print('error:', e)
    text = lk.image[lk.text_idx]
    for n, v, size, _ in lk.funcs:
        want = addrs.get(n, syms.get(n))
        if want is not None and want != base + v:
            print(f'{n}: compiled at 0x{base + v:08X} but the original is at 0x{want:08X} (functions must be consecutive, in original order)')
            ok = False
            continue
        if precompiled:
            asm_path = os.path.join(ROOT, MOD.ASM, n + '.s')
            if want is None or not os.path.isfile(asm_path):
                print(f'{n}: no original function range for standalone object verification')
                ok = False
                continue
            with open(asm_path) as reference:
                extent = re.search(r'^nonmatching\s+' + re.escape(n) + r',\s*(0x[0-9a-fA-F]+|\d+)', reference.read(), re.M)
            if not extent or size != int(extent[1], 0):
                print(f'{n}: object size {size} differs from the original function range')
                ok = False
                continue
        same = bytes(text[v:v + size]) == game.read(base + v, size)
        note = ''
        if not same:
            mine_b, orig_b = bytes(text[v:v + size]), game.read(base + v, size)
            words = sum(mine_b[k:k + 4] != orig_b[k:k + 4] for k in range(0, size, 4))
            osize = original_size(n)
            note = f'; {words} of {size // 4} instruction words differ in place'
            if osize and osize != size:
                note += f'; this build is {size} bytes, the original {osize} (use --diff for an aligned view)'
        print(f'{n}: {"MATCH" if same else "DIFF"} ({size} bytes at 0x{base + v:08X}){note}')
        ok &= same
        if not same and show_diff:
            diff_func(lk, n)
    for b in lk.check_sections():
        print(f'{path}: {b}')
        ok = False
    return ok


def main():
    args = sys.argv[1:]
    syms, game = load_symbols(), Game()
    if '--stage' in args or '--stage-object' in args:
        precompiled = '--stage-object' in args
        option = '--stage-object' if precompiled else '--stage'
        path = args[args.index(option) + 1]
        ok = stage(path, syms, game, '--diff' in args, precompiled=precompiled)
        if '--dump' in args and not precompiled:
            dump_rtl(path)
        print('OK' if ok else 'MISMATCH')
        sys.exit(0 if ok else 1)
    only = args[args.index('--file') + 1] if '--file' in args else None
    func = args[args.index('--func') + 1] if '--func' in args else None
    found_func = False
    total_f = done_f = total_b = done_b = 0
    ok = True
    for src, start, end in UNITS:
        if only and os.path.normpath(only) != os.path.normpath(src):
            continue
        obj = compile_unit(src)
        lk = Linked(obj, start, syms, game, asm_names(src))
        text = bytes(lk.image[lk.text_idx])
        if src in libgcc_units:
            # The linker aligns the objects to 8 bytes and the end of .text to 16.
            alignment = 16 if end == MOD.TEXT[1] else 8
            text += bytes(-(start + len(text)) % alignment)
        orig = game.read(start, end - start)
        for e in sorted(set(lk.errors)):
            print('error:', e)
            ok = False
        if len(text) != end - start:
            print(f'{src}: .text is 0x{len(text):X} bytes, the original range is 0x{end - start:X}')
            ok = False
        for b in lk.check_sections():
            print(f'{src}: {b}')
            ok = False
        bad_funcs = []
        for n, v, size, is_c in lk.funcs:
            total_f += 1
            total_b += size
            same = text[v:v + size] == orig[v:v + size]
            if not same:
                bad_funcs.append(n)
            elif is_c:
                done_f += 1
                done_b += size
        if text != orig:
            ok = False
            first = next((i for i, (a, b) in enumerate(zip(text, orig)) if a != b), min(len(text), len(orig)))
            print(f'{src}: differs from the original at 0x{start + first:08X}; functions that differ: {", ".join(bad_funcs[:20])}')
        if func and any(n == func for n, _, _, _ in lk.funcs):
            diff_func(lk, func)
            found_func = True
    if func and not found_func:
        print(f'{func}: not found')
        ok = False
    print(f'{"OK" if ok else "MISMATCH"}: {done_f}/{total_f} functions decompiled and matching '
          f'({done_b}/{total_b} bytes, {100.0 * done_b / max(1, total_b):.2f}%)')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
