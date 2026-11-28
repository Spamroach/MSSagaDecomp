"""Dump PS2 ELF program headers and section headers (no dependencies)."""
import struct, sys

def main(path):
    d = open(path, 'rb').read()
    (ident, etype, mach, ver, entry, phoff, shoff, flags, ehsize,
     phentsize, phnum, shentsize, shnum, shstrndx) = struct.unpack_from('<16sHHIIIIIHHHHHH', d, 0)
    print(f"entry=0x{entry:08x} flags=0x{flags:08x} phnum={phnum} shnum={shnum}")
    for i in range(phnum):
        t, off, va, pa, fsz, msz, fl, al = struct.unpack_from('<8I', d, phoff + i * phentsize)
        print(f"  PH{i}: type={t} off=0x{off:x} va=0x{va:08x} filesz=0x{fsz:x} memsz=0x{msz:x} flags={fl}")
    shs = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    stroff = shs[shstrndx][4]
    def name(o):
        e = d.index(b'\0', stroff + o)
        return d[stroff + o:e].decode()
    for i, s in enumerate(shs):
        print(f"  [{i:2}] {name(s[0]):<20} type={s[1]:<10x} addr=0x{s[3]:08x} off=0x{s[4]:06x} size=0x{s[5]:06x} flags={s[2]:x}")

if __name__ == '__main__':
    main(sys.argv[1])
