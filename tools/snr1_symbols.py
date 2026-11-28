"""Extract the SN Systems SNR1 export symbol table from the main ELF's .sndata section.

Layout observed in SLUS_212.70 (.sndata @ 0x385080):
  +0x00 'SNR1'  +0x04 ptr to table A (12-byte entries) +0x08 count A
  +0x0C ptr to symbol table (12-byte entries: name_ptr, address, info) +0x10 symbol count
Writes symbols as "address name info" lines, sorted by address.
"""
import struct, sys

TEXT_LO, TEXT_HI = 0x100000, 0x285290

def main(elf, out):
    d = open(elf, 'rb').read()
    phoff = struct.unpack_from('<I', d, 0x1c)[0]
    _, foff, vaddr, _, fsz, _, _, _ = struct.unpack_from('<8I', d, phoff)
    rd = lambda va, n: d[va - vaddr + foff: va - vaddr + foff + n]
    sn = 0x385080
    magic, pa, na, ps, ns = struct.unpack('<4s4I', rd(sn, 20))
    assert magic == b'SNR1'
    syms = []
    for i in range(ns):
        np, addr, info = struct.unpack('<3I', rd(ps + 12 * i, 12))
        raw = rd(np, 128)
        name = raw[:raw.index(b'\0')].decode('ascii', 'replace')
        syms.append((addr, name, info))
    syms.sort()
    with open(out, 'w') as f:
        for a, n, inf in syms:
            kind = 'func' if TEXT_LO <= a < TEXT_HI else 'data'
            f.write(f"0x{a:08x} {kind} {n} 0x{inf:08x}\n")
    nf = sum(1 for a, _, _ in syms if TEXT_LO <= a < TEXT_HI)
    print(f"{ns} symbols ({nf} in .text) -> {out}")

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
