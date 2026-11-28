"""Decompress every entry of the AFS in memory and report per-format counts and failures (no files written)."""
import collections, os, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ps2dec, afs_extract
t = time.time(); stats = collections.Counter(); fails = []
with open(sys.argv[1], 'rb') as f:
    for i, nm, off, sz in afs_extract.read_toc(f):
        f.seek(off); d = f.read(sz)
        try:
            _, m = ps2dec.decompress(d); stats[m or d[:4]] += 1
        except Exception as e:
            fails.append((i, nm, d[:4], str(e)[:80]))
print('formats:', dict(stats)); print('failures:', len(fails))
for x in fails[:20]: print('  ', x)
print(f'{time.time()-t:.0f}s')
