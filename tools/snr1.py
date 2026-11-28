"""SN Systems SNR1 relocatable module (PS2 DLL) parser + relocator, matching the game's loader
(snDllLoaded @0x132318 -> FUN_00131ef8 relocate, FUN_00131758 apply, FUN_001316a8 lookup).

Header (all pointers are module-relative before load, absolute after):
  +00 'SNR1'
  +04 reloc table ptr      +08 reloc count       (12-byte entries: offset, info, addend)
  +0C symbol table ptr     +10 symbol count      (12-byte entries: name_ptr, value, hash:u16 type:u8 flag:u8)
  +14 relmod info ptr      +18 init function     +1C (ptr, rebased)
  +20 pointer list ptr     +24 pointer count     (each nonzero word rebased)
  +28 required alignment   +2C total size        +30 next-module link (runtime)

Symbol types: 0 local (value rebased), 1 import (resolved by name+hash against loaded modules),
2 export (rebased, must not clash), 3 weak export (rebased), 4 absolute export.
Reloc info: low byte = type, info >> 8 = symbol index; target = sym.value + addend.
Reloc types: 0 none, 1 16-bit, 2 32-bit, 4 jump26, 5 hi16 (+0x8000 carry), 6 lo16,
             0x77..0x7B DVP/VU (see apply_reloc).

CLI:  py -P -E tools/snr1.py info <module.bin>
      py -P -E tools/snr1.py reloc <module.bin> <base> <main_symbols.txt> <out.bin>
"""
import collections
import struct
import sys

SYM_TYPES = {0: 'local', 1: 'import', 2: 'export', 3: 'weak', 4: 'abs'}


def name_hash(name):
    """snDllGetFunctionAddress hash: h = h*31 + c (signed chars), truncated to 16 bits."""
    h = 0
    for c in name.encode('latin-1'):
        if c >= 0x80:
            c -= 256
        h = (h * 31 + c) & 0xFFFF
    return h


class Module:
    def __init__(self, data):
        self.data = bytearray(data)
        (magic, self.reloc_ptr, self.reloc_n, self.sym_ptr, self.sym_n, self.relmod, self.init,
         self.unk1c, self.ptrlist, self.ptr_n, self.align, self.size) = struct.unpack_from('<4s11I', data, 0)
        if magic != b'SNR1':
            raise ValueError('not an SNR1 module')
        self.syms = []
        for i in range(self.sym_n):
            np_, val, h, t, fl = struct.unpack_from('<IIHBB', data, self.sym_ptr + 12 * i)
            self.syms.append({'idx': i, 'name': self.cstr(np_), 'value': val, 'hash': h, 'type': t, 'flag': fl})
        self.relocs = [struct.unpack_from('<III', data, self.reloc_ptr + 12 * i) for i in range(self.reloc_n)]

    def cstr(self, off):
        end = self.data.index(b'\0', off)
        return self.data[off:end].decode('latin-1')

    def relocate(self, base, imports):
        """Returns a relocated copy loaded at `base`. `imports`: dict name -> absolute address.
        Mirrors FUN_00131ef8 except the runtime linking/export bookkeeping."""
        if base & (self.align - 1):
            raise ValueError(f'base 0x{base:x} not aligned to 0x{self.align:x}')
        d = bytearray(self.data)
        w32 = lambda off, v: struct.pack_into('<I', d, off, v & 0xFFFFFFFF)
        r32 = lambda off: struct.unpack_from('<I', d, off)[0]
        for off in (4, 0xC, 0x14, 0x18, 0x1C, 0x20):
            if r32(off):
                w32(off, r32(off) + base)
        w32(0x30, 0)
        values, missing = [], []
        for s in self.syms:
            so = self.sym_ptr + 12 * s['idx']
            w32(so, s['value'] and 0 or 0)  # placeholder, rewritten below
            w32(so, struct.unpack_from('<I', self.data, so)[0] + base)  # name ptr rebased
            t = s['type']
            if t in (0, 2, 3):
                v = s['value'] + base
            elif t == 1:
                v = imports.get(s['name'])
                if v is None:
                    missing.append(s['name'])
                    v = 0
            elif t == 4:
                v = s['value']
            else:
                raise ValueError(f"symbol {s['name']}: unknown type {t}")
            w32(so + 4, v)
            d[so + 11] = 0
            values.append(v)
        bad = collections.Counter()
        for i, (off, info, addend) in enumerate(self.relocs):
            ro = self.reloc_ptr + 12 * i
            w32(ro, off + base)
            typ, si = info & 0xFF, info >> 8
            if not apply_reloc(d, off, base + off, typ, (values[si] + addend) & 0xFFFFFFFF):
                bad[typ] += 1
        p = self.ptrlist
        for i in range(self.ptr_n):
            if r32(p + 4 * i):
                w32(p + 4 * i, r32(p + 4 * i) + base)
        return d, missing, bad

    def summary(self):
        tc = collections.Counter(SYM_TYPES.get(s['type'], s['type']) for s in self.syms)
        rc = collections.Counter(info & 0xFF for _, info, _ in self.relocs)
        lines = [f'size=0x{self.size:x} align=0x{self.align:x} init=0x{self.init:x} relmod=0x{self.relmod:x} '
                 f'unk1c=0x{self.unk1c:x} ptrlist=0x{self.ptrlist:x}/{self.ptr_n}',
                 f'symbols={self.sym_n} {dict(tc)}',
                 f'relocs={self.reloc_n} types={{{", ".join(f"0x{k:x}: {v}" for k, v in sorted(rc.items()))}}}']
        hash_bad = sum(1 for s in self.syms if name_hash(s['name']) != s['hash'])
        lines.append(f'symbol name hashes not matching: {hash_bad}')
        return '\n'.join(lines)


def apply_reloc(d, off, addr, typ, val):
    """FUN_00131758. Returns False where the game would report failure."""
    ins = struct.unpack_from('<I', d, off)[0]
    is_break = (ins & 0xFC00003F) == 0xD
    put = lambda v: struct.pack_into('<I', d, off, v & 0xFFFFFFFF)
    put16 = lambda v: struct.pack_into('<H', d, off, v & 0xFFFF)
    if typ == 0:
        return True
    if typ == 1:
        put16(val); return True
    if typ == 2:
        put(val); return True
    if typ == 4:
        if is_break: return False
        put((ins & 0xFC000000) | ((val >> 2) & 0x3FFFFFF)); return True
    if typ == 5:
        if is_break: return False
        put16((val + 0x8000) >> 16); return True
    if typ == 6:
        if is_break: return False
        put16(val); return True
    if typ == 0x77:
        put((ins & 0xFFE0003F) | ((val & 0x3FFF8) << 3)); return True
    if typ == 0x78:
        put((ins & 0xFFFFF800) | (((val - addr) >> 3) & 0x7FF)); return True
    if typ == 0x79:
        put((ins & 0x8000000F) | (val & 0x7FFFFFF0)); return True
    if typ == 0x7A:
        put((ins & 0xFFFFF800) | ((val >> 4) & 0x7FF)); return True
    if typ == 0x7B:
        put((ins & 0xFE1FF800) | ((val >> 3) & 0x7FF) | (((val >> 3) & 0x7800) << 10)); return True
    return False


def load_main_symbols(path):
    """analysis/main_symbols.txt -> {name: address} for the main ELF's exports."""
    syms = {}
    for line in open(path):
        p = line.split()
        if len(p) >= 3 and int(p[0], 16):
            syms[p[2]] = int(p[0], 16)
    return syms


if __name__ == '__main__':
    cmd = sys.argv[1]
    m = Module(open(sys.argv[2], 'rb').read())
    if cmd == 'info':
        print(m.summary())
        for s in m.syms[:int(sys.argv[3]) if len(sys.argv) > 3 else 0]:
            print(f"  {s['idx']:4} {SYM_TYPES.get(s['type'], s['type']):6} 0x{s['value']:08x} {s['name']}")
    elif cmd == 'reloc':
        base = int(sys.argv[3], 0)
        out, missing, bad = m.relocate(base, load_main_symbols(sys.argv[4]))
        open(sys.argv[5], 'wb').write(out)
        print(f'relocated to 0x{base:08x}: missing imports={len(missing)} {missing[:10]} failed relocs={dict(bad)}')
