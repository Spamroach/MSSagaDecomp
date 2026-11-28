"""Minimal PS2 VU micro-mode disassembler (upper + lower instruction pairs).

Usage:
  py -3 tools/vudis.py <vu1 snapshot .bin from PS2X_VU1_DUMP> [startPC endPC]
  py -3 tools/vudis.py --annotate <trace.txt from PS2X_VU1_TRACE>   (appends disassembly to each line)
"""
import re
import struct
import sys

BC = 'xyzw'


def dest(w):
    d = (w >> 21) & 0xF
    return ''.join(c for c, bit in zip('xyzw', (8, 4, 2, 1)) if d & bit)


def upper(w):
    flags = ''.join(f for f, bit in (('I', 31), ('E', 30), ('M', 29), ('D', 28), ('T', 27)) if (w >> bit) & 1)
    op = w & 0x3F
    ft, fs, fd = (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
    d = dest(w)
    std = {0x1C: 'MULq', 0x1D: 'MAXi', 0x1E: 'MULi', 0x1F: 'MINIi', 0x20: 'ADDq', 0x21: 'MADDq', 0x22: 'ADDi',
           0x23: 'MADDi', 0x24: 'SUBq', 0x25: 'MSUBq', 0x26: 'SUBi', 0x27: 'MSUBi', 0x28: 'ADD', 0x29: 'MADD',
           0x2A: 'MUL', 0x2B: 'MAX', 0x2C: 'SUB', 0x2D: 'MSUB', 0x2E: 'OPMSUB', 0x2F: 'MINI'}
    if op < 0x1C:
        name = ['ADD', 'SUB', 'MADD', 'MSUB', 'MAX', 'MINI', 'MUL'][op >> 2]
        if name is None:
            return f'?up{w:08x}', flags
        return f'{name}{BC[op & 3]}.{d} vf{fd}, vf{fs}, vf{ft}{BC[op & 3]}', flags
    if op in std:
        name = std[op]
        if name.endswith(('q', 'i')):
            return f'{name}.{d} vf{fd}, vf{fs}, {name[-1].upper()}', flags
        return f'{name}.{d} vf{fd}, vf{fs}, vf{ft}', flags
    if op >= 0x3C:
        sp = (w & 3) | ((w >> 4) & 0x7C)
        if sp < 0x10:
            name = ['ADDA', 'SUBA', 'MADDA', 'MSUBA'][sp >> 2]
            return f'{name}{BC[sp & 3]}.{d} ACC, vf{fs}, vf{ft}{BC[sp & 3]}', flags
        if 0x10 <= sp <= 0x17:
            kind = 'ITOF' if sp < 0x14 else 'FTOI'
            return f'{kind}{[0, 4, 12, 15][sp & 3]}.{d} vf{ft}, vf{fs}', flags
        if 0x18 <= sp <= 0x1B:
            return f'MULA{BC[sp & 3]}.{d} ACC, vf{fs}, vf{ft}{BC[sp & 3]}', flags
        names = {0x1C: 'MULAq', 0x1D: 'ABS', 0x1E: 'MULAi', 0x1F: 'CLIPw', 0x20: 'ADDAq', 0x21: 'MADDAq',
                 0x22: 'ADDAi', 0x23: 'MADDAi', 0x24: 'SUBAq', 0x25: 'MSUBAq', 0x26: 'SUBAi', 0x27: 'MSUBAi',
                 0x28: 'ADDA', 0x29: 'MADDA', 0x2A: 'MULA', 0x2C: 'SUBA', 0x2D: 'MSUBA', 0x2E: 'OPMULA', 0x2F: 'NOP'}
        n = names.get(sp, f'?usp{sp:02x}')
        if n == 'NOP':
            return 'NOP', flags
        if n == 'ABS':
            return f'ABS.{d} vf{ft}, vf{fs}', flags
        if n == 'CLIPw':
            return f'CLIPw.xyz vf{fs}, vf{ft}w', flags
        return f'{n}.{d} ACC, vf{fs}' + ('' if n.endswith(('q', 'i')) else f', vf{ft}'), flags
    return f'?up{w:08x}', flags


def imm11(w):
    v = w & 0x7FF
    return v - 0x800 if v & 0x400 else v


def lower(w, pc):
    if w in (0, 0x8000033C):
        return 'NOP'
    hi = (w >> 25) & 0x7F
    ft, fs = (w >> 16) & 31, (w >> 11) & 31
    it, is_ = ft & 15, fs & 15
    d = dest(w)
    tgt = lambda: (pc + 8 + imm11(w) * 8) & 0x3FFF
    prim = {0x00: f'LQ.{d} vf{ft}, {imm11(w)}(vi{is_})', 0x01: f'SQ.{d} vf{fs}, {imm11(w)}(vi{it})',
            0x04: f'ILW.{d} vi{it}, {imm11(w)}(vi{is_})', 0x05: f'ISW.{d} vi{it}, {imm11(w)}(vi{is_})',
            0x08: f'IADDIU vi{it}, vi{is_}, {(w & 0x7FF) | ((w >> 10) & 0x7800)}',
            0x09: f'ISUBIU vi{it}, vi{is_}, {(w & 0x7FF) | ((w >> 10) & 0x7800)}',
            0x10: f'FCEQ vi1, 0x{w & 0xFFFFFF:x}', 0x11: f'FCSET 0x{w & 0xFFFFFF:x}',
            0x12: f'FCAND vi1, 0x{w & 0xFFFFFF:x}', 0x13: f'FCOR vi1, 0x{w & 0xFFFFFF:x}',
            0x14: 'FSEQ', 0x15: 'FSSET', 0x16: f'FSAND vi{it}', 0x17: 'FSOR', 0x18: f'FMEQ vi{it}, vi{is_}',
            0x1A: f'FMAND vi{it}, vi{is_}', 0x1B: f'FMOR vi{it}, vi{is_}', 0x1C: f'FCGET vi{it}',
            0x20: f'B 0x{tgt():x}', 0x21: f'BAL vi{it}, 0x{tgt():x}', 0x24: f'JR vi{is_}', 0x25: f'JALR vi{it}, vi{is_}',
            0x28: f'IBEQ vi{it}, vi{is_}, 0x{tgt():x}', 0x29: f'IBNE vi{it}, vi{is_}, 0x{tgt():x}',
            0x2C: f'IBLTZ vi{is_}, 0x{tgt():x}', 0x2D: f'IBGTZ vi{is_}, 0x{tgt():x}',
            0x2E: f'IBLEZ vi{is_}, 0x{tgt():x}', 0x2F: f'IBGEZ vi{is_}, 0x{tgt():x}'}
    if hi in prim:
        return prim[hi]
    if hi != 0x40:
        return f'?lo{w:08x}'
    op = w & 0x3F
    id_ = (w >> 6) & 15
    if op == 0x30:
        return f'IADD vi{id_}, vi{is_}, vi{it}'
    if op == 0x31:
        return f'ISUB vi{id_}, vi{is_}, vi{it}'
    if op == 0x32:
        v = (w >> 6) & 31
        v = v - 32 if v & 16 else v
        return f'IADDI vi{it}, vi{is_}, {v}'
    if op == 0x34:
        return f'IAND vi{id_}, vi{is_}, vi{it}'
    if op == 0x35:
        return f'IOR vi{id_}, vi{is_}, vi{it}'
    if op < 0x3C:
        return f'?lo{w:08x}'
    sp = (w & 3) | ((w >> 4) & 0x7C)
    fsf, ftf = BC[(w >> 21) & 3], BC[(w >> 23) & 3]
    names = {0x30: f'MOVE.{d} vf{ft}, vf{fs}', 0x31: f'MR32.{d} vf{ft}, vf{fs}', 0x34: f'LQI.{d} vf{ft}, (vi{is_}++)',
             0x35: f'SQI.{d} vf{fs}, (vi{it}++)', 0x36: f'LQD.{d} vf{ft}, (--vi{is_})', 0x37: f'SQD.{d} vf{fs}, (--vi{it})',
             0x38: f'DIV Q, vf{fs}{fsf}, vf{ft}{ftf}', 0x39: f'SQRT Q, vf{ft}{ftf}', 0x3A: f'RSQRT Q, vf{fs}{fsf}, vf{ft}{ftf}',
             0x3B: 'WAITQ', 0x3C: f'MTIR vi{it}, vf{fs}{fsf}', 0x3D: f'MFIR.{d} vf{ft}, vi{is_}',
             0x3E: f'ILWR.{d} vi{it}, (vi{is_})', 0x3F: f'ISWR.{d} vi{it}, (vi{is_})', 0x40: 'RNEXT', 0x41: 'RGET',
             0x42: 'RINIT', 0x43: 'RXOR', 0x64: f'MFP.{d} vf{ft}, P', 0x68: f'XTOP vi{it}', 0x69: f'XITOP vi{it}',
             0x6C: f'XGKICK vi{is_}', 0x70: f'ESADD P, vf{fs}', 0x71: f'ERSADD P, vf{fs}', 0x72: f'ELENG P, vf{fs}',
             0x73: f'ERLENG P, vf{fs}', 0x74: f'EATANxy P, vf{fs}', 0x75: f'EATANxz P, vf{fs}', 0x76: f'ESUM P, vf{fs}',
             0x78: f'ESQRT P, vf{fs}{fsf}', 0x79: f'ERSQRT P, vf{fs}{fsf}', 0x7A: f'ERCPR P, vf{fs}{fsf}', 0x7B: 'WAITP',
             0x7C: f'ESIN P, vf{fs}{fsf}', 0x7D: f'EATAN P, vf{fs}{fsf}', 0x7E: f'EEXP P, vf{fs}{fsf}'}
    return names.get(sp, f'?lsp{sp:02x}')


def pair(up, lo, pc):
    u, flags = upper(up)
    if 'I' in flags:
        lo_text = f'LOI {struct.unpack("<f", struct.pack("<I", lo))[0]:g}'
    else:
        lo_text = lower(lo, pc)
    return f'{u:<40} {lo_text:<34} {flags}'


def main():
    if sys.argv[1] == '--annotate':
        for line in open(sys.argv[2]):
            m = re.match(r'pc=([0-9a-f]+) .*U=([0-9a-f]+) L=([0-9a-f]+)', line)
            if m:
                pc, up, lo = (int(x, 16) for x in m.groups())
                print(line.rstrip('\n'))
                print('      ' + pair(up, lo, pc))
        return
    data = open(sys.argv[1], 'rb').read()
    state = 664
    code = data[8 + state:8 + state + 16384]
    start = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0
    end = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x4000
    for pc in range(start, end, 8):
        lo, up = struct.unpack_from('<II', code, pc)
        print(f'{pc:04x}: {pair(up, lo, pc)}')


if __name__ == '__main__':
    main()
