"""Summarize an AFS archive: entry count, sizes, and the filename table if present."""
import struct, sys, collections

def main(path, show=20):
    with open(path, 'rb') as f:
        hdr = f.read(8)
        assert hdr[:4] == b'AFS\0', hdr
        n = struct.unpack_from('<I', hdr, 4)[0]
        tab = f.read(8 * (n + 1))
        ents = [struct.unpack_from('<II', tab, 8 * i) for i in range(n)]
        name_off, name_sz = struct.unpack_from('<II', tab, 8 * n)
        if name_off == 0:  # some AFS put the name table pointer just before the first file
            f.seek(ents[0][0] - 8); name_off, name_sz = struct.unpack('<II', f.read(8))
        print(f"entries={n} name_table=0x{name_off:x} size=0x{name_sz:x}")
        names = []
        if name_off:
            f.seek(name_off)
            nt = f.read(name_sz)
            for i in range(n):
                rec = nt[48 * i:48 * i + 48]
                names.append(rec[:32].split(b'\0')[0].decode('ascii', 'replace'))
        exts = collections.Counter()
        magics = collections.Counter()
        for i, (off, sz) in enumerate(ents):
            nm = names[i] if names else ''
            exts[nm.rsplit('.', 1)[-1].lower() if '.' in nm else '(none)'] += 1
            if i < 4000 and sz:
                f.seek(off); magics[f.read(4)] += 1
        print("extensions:", exts.most_common(30))
        print("magics (first 4000):", [(k.hex(), v) for k, v in magics.most_common(15)])
        for i in range(min(show, n)):
            print(f"  {i:5} off=0x{ents[i][0]:08x} size={ents[i][1]:9} {names[i] if names else ''}")

if __name__ == '__main__':
    main(sys.argv[1])
