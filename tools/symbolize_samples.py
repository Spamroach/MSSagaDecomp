"""Map MSSAGA_SAMPLE output (module rva count) to functions using the MSVC linker map (/MAP).
usage: py -3 tools/symbolize_samples.py <samples.txt> <mssaga.map> [top]"""
import bisect, collections, re, sys

def load_map(path):
    base = 0x140000000
    syms = []
    with open(path, errors='replace') as f:
        for line in f:
            m = re.match(r'\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{16})\s', line)
            if m:
                rva = int(m.group(2), 16) - base
                if rva > 0:
                    syms.append((rva, m.group(1)))
            elif 'Preferred load address is' in line:
                base = int(line.split()[-1], 16)
    syms.sort()
    return [s[0] for s in syms], [s[1] for s in syms]

def main():
    samples, mapfile = sys.argv[1], sys.argv[2]
    top = int(sys.argv[3]) if len(sys.argv) > 3 else 40
    addrs, names = load_map(mapfile)
    by_fn = collections.Counter(); by_mod = collections.Counter(); total = 0
    for line in open(samples):
        if line.startswith('#') or line.startswith('stack '):
            continue
        mod, rva, cnt = line.split(); rva = int(rva, 16); cnt = int(cnt)
        total += cnt; by_mod[mod] += cnt
        if mod.lower().endswith('.exe'):
            i = bisect.bisect_right(addrs, rva) - 1
            by_fn[names[i] if i >= 0 else '?'] += cnt
        else:
            by_fn['[' + mod + ']'] += cnt
    print('total', total)
    for mod, c in by_mod.most_common():
        print(f'  {100*c/total:5.1f}% {mod}')
    print()
    for fn, c in by_fn.most_common(top):
        print(f'{100*c/total:5.1f}% {c:6d} {fn}')

if __name__ == '__main__' and False:
    pass

def stacks(samples, mapfile, top=25):
    addrs, names = load_map(mapfile)
    def sym(rva):
        if rva == 0: return '-'
        i = bisect.bisect_right(addrs, rva) - 1
        n = names[i] if i >= 0 else '?'
        n = re.sub(r'@@.*', '', n).lstrip('?')
        return n
    agg = collections.Counter(); total = 0
    for line in open(samples):
        if not line.startswith('stack '): continue
        _, key, cnt = line.split(); cnt = int(cnt); total += cnt
        parts = key.split('|')
        agg[' <- '.join(sym(int(p, 16)) for p in parts[1:])] += cnt
    print('\nstacks (first exe frames above the leaf):')
    for k, c in agg.most_common(top):
        print(f'{100*c/total:5.1f}% {k}')


if __name__ == '__main__':
    main()
    if len(sys.argv) > 4 and sys.argv[4] == 'stacks':
        stacks(sys.argv[1], sys.argv[2])
