"""Cross-module import graph for the SNR1 overlays: which module satisfies each import."""
import collections, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import snr1
d, main_syms = sys.argv[1], snr1.load_main_symbols(sys.argv[2])
mods = {f[:-8]: snr1.Module(open(os.path.join(d, f), 'rb').read()) for f in sorted(os.listdir(d)) if f.endswith('_dll.bin')}
exports = collections.defaultdict(list)
for n, m in mods.items():
    for s in m.syms:
        if s['type'] in (2, 3, 4) and s['name']:
            exports[s['name']].append(n)
dup = {k: v for k, v in exports.items() if len(v) > 1}
print(f'names exported by more than one module: {len(dup)}', list(dup.items())[:8])
for n, m in mods.items():
    src = collections.Counter(); unres = []
    for s in m.syms:
        if s['type'] != 1: continue
        if s['name'] in main_syms: src['MAIN'] += 1
        elif s['name'] in exports: src['+'.join(exports[s['name']])] += 1
        else: unres.append(s['name'])
    print(f'{n:7} needs {dict(src)} unresolved={len(unres)} {unres[:6]}')
