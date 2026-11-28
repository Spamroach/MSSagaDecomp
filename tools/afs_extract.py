"""Extract files from AFSLIST0.AFS, optionally decompressing CMP0/RLN0/SD0 entries.

Usage:
  py -I tools/afs_extract.py <afs> <out_dir> [--decompress] [--match GLOB ...] [--index N ...] [--list]

Decompressed files keep their name with '.cmp' replaced by '.bin'. A manifest (manifest.tsv) records
index, name, offset, stored size, magic, and decompressed size for everything written.
"""
import argparse
import fnmatch
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ps2dec  # noqa: E402


def read_toc(f):
    hdr = f.read(8)
    if hdr[:4] != b'AFS\0':
        raise ValueError('not an AFS archive')
    n = struct.unpack_from('<I', hdr, 4)[0]
    tab = f.read(8 * (n + 1))
    ents = [struct.unpack_from('<II', tab, 8 * i) for i in range(n)]
    name_off, name_sz = struct.unpack_from('<II', tab, 8 * n)
    names = [f'{i:05d}.bin' for i in range(n)]
    if name_off:
        f.seek(name_off)
        nt = f.read(name_sz)
        for i in range(n):
            nm = nt[48 * i:48 * i + 32].split(b'\0')[0].decode('ascii', 'replace')
            if nm:
                names[i] = nm
    return [(i, names[i], off, sz) for i, (off, sz) in enumerate(ents)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('afs')
    ap.add_argument('out_dir')
    ap.add_argument('--decompress', action='store_true')
    ap.add_argument('--match', nargs='*', default=[])
    ap.add_argument('--index', nargs='*', type=int, default=[])
    ap.add_argument('--list', action='store_true')
    a = ap.parse_args()

    with open(a.afs, 'rb') as f:
        toc = read_toc(f)
        sel = [e for e in toc
               if (not a.match and not a.index)
               or e[0] in a.index
               or any(fnmatch.fnmatch(e[1].lower(), m.lower()) for m in a.match)]
        if a.list:
            for i, nm, off, sz in sel:
                print(f'{i:5} 0x{off:08x} {sz:9} {nm}')
            return
        os.makedirs(a.out_dir, exist_ok=True)
        rows, fails = [], 0
        for i, nm, off, sz in sel:
            f.seek(off)
            data = f.read(sz)
            magic, out_name = data[:4], nm
            if a.decompress:
                try:
                    data, m = ps2dec.decompress(data)
                except Exception as e:  # keep going, report at end
                    print(f'FAIL {i} {nm}: {e}', file=sys.stderr)
                    fails += 1
                    continue
                if m is not None and nm.lower().endswith('.cmp'):
                    out_name = nm[:-4] + '.bin'
            with open(os.path.join(a.out_dir, out_name), 'wb') as o:
                o.write(data)
            rows.append(f'{i}\t{nm}\t0x{off:08x}\t{sz}\t{magic.hex()}\t{len(data)}')
        with open(os.path.join(a.out_dir, 'manifest.tsv'), 'a') as mf:
            mf.write('\n'.join(rows) + ('\n' if rows else ''))
        print(f'wrote {len(rows)} files to {a.out_dir}, {fails} failures')


if __name__ == '__main__':
    main()
