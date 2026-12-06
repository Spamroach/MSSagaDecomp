"""Pick the next batches of overlay functions to work on (for the scheduled decompilation runs).

Usage (from decomp/):  py -3 tools/next_batches.py [--limit 40] [--dry] [--max-funcs 8] [--only MOD,MOD]

Looks at every overlay module in priority order and lists the game functions that are still INCLUDE_ASM.
A function is left out when the same code (address fields masked) is still undecompiled in a module of
higher priority: it will be ported from there with tools/port.py. The rest is grouped into batches of
neighbouring functions. Each batch gets an id, a list file ovl/MOD/sched/<id>.txt and a work directory
ovl/MOD/work/<id>/ (with scratch/ and nonmatching/). Lines of the list file:

    NAME 0xADDR SIZE KIND [existing file]

KIND is `new` (nothing yet), `retry` (a draft that does not match exists: the path follows) or `fix`
(a staging file exists that matches alone but could not be merged, or a ported copy that differs: the path
follows). Prints the chosen batches as JSON ([{"mod": ..., "id": ...}, ...]) on the last line.
"""
import glob
import hashlib
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import accept
import claims

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PRIORITY = ['sento', 'bmap', 'tmap', 'fmap', 'sub', 'emov', 'title', 'staff']
MAX_FUNCS, MAX_BYTES = 8, 3000


def load(mod):
    d = os.path.join(ROOT, 'ovl', mod)
    b = sorted(glob.glob(os.path.join(ROOT, '..', 'extracted', 'overlays', mod + '@*.bin')))[0]
    base = int(os.path.basename(b).split('@')[1][:8], 16)
    data = open(b, 'rb').read()
    funcs = []
    for bf in sorted(glob.glob(os.path.join(d, 'batches', '[a-z][0-9][0-9][0-9].txt'))):
        for line in open(bf):
            n, a, s = line.split()
            funcs.append((n, int(a, 16), int(s)))
    left = set()
    for src in glob.glob(os.path.join(d, 'src', '*.c')):
        left |= set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', open(src).read()))

    def sig(a, s):
        code = data[a - base:a - base + s]
        out = bytearray()
        for k in range(0, len(code) - 3, 4):
            w = struct.unpack_from('<I', code, k)[0]
            op = w >> 26
            if op in (2, 3):
                w &= 0xFC000000
            elif op in (15, 9, 13, 8) or 32 <= op <= 63:
                w &= 0xFFFF0000
            out += struct.pack('<I', w)
        return hashlib.md5(bytes(out)).hexdigest()

    return [(n, a, s, sig(a, s)) for n, a, s in funcs if n in left]


def existing(mod, name):
    """(kind, path) from the staging files already there."""
    work = os.path.join(ROOT, 'ovl', mod, 'work')
    hits = [p for p in glob.glob(os.path.join(work, '*', name + '.c')) + glob.glob(os.path.join(work, '*', 'nonmatching', name + '.c'))
            if os.sep + '_merge_tmp' + os.sep not in p]
    if not hits:
        return 'new', ''
    hits.sort(key=os.path.getmtime, reverse=True)
    good = [p for p in hits if os.sep + 'nonmatching' + os.sep not in p]
    p = (good or hits)[0]
    return ('fix' if good else 'retry'), os.path.relpath(p, ROOT).replace(os.sep, '/')


def main():
    args = sys.argv[1:]
    limit = int(args[args.index('--limit') + 1]) if '--limit' in args else 40
    max_funcs = int(args[args.index('--max-funcs') + 1]) if '--max-funcs' in args else MAX_FUNCS
    only = args[args.index('--only') + 1].split(',') if '--only' in args else None
    counter_path = os.path.join(ROOT, 'build', 'sched_counter.txt')
    counter = int(open(counter_path).read()) if os.path.exists(counter_path) else 0
    claimed = set()                    # code signatures a higher-priority module still has to do
    items, summary = [], []
    taken = claims.claimed()
    for mod in PRIORITY:
        if mod in taken:
            # Its code is someone else's: copies of it in other modules come from it by porting later.
            claimed |= {f[3] for f in load(mod)}
            summary.append(f'{mod}: claimed by {taken[mod]} (config/claims.txt), skipped')
            continue
        if not os.path.isdir(os.path.join(ROOT, 'ovl', mod, 'batches')):
            continue
        left = load(mod)
        kept = accept.names(mod)       # accepted as non-matching C (tools/accept.py): not handed out again
        mine = [f for f in left if f[3] not in claimed and f[0] not in kept]
        claimed |= {f[3] for f in left}
        summary.append(f'{mod}: {len(left)} functions left, {len(mine)} to work on here'
                       + (f', {len(kept)} kept as non-matching C' if kept else ''))
        batches, cur, size = [], [], 0
        for f in mine:
            gap = cur and f[1] - (cur[-1][1] + cur[-1][2]) > 0x4000
            if cur and (size + f[2] > MAX_BYTES or len(cur) >= max_funcs or gap):
                batches.append(cur)
                cur, size = [], 0
            cur.append(f)
            size += f[2]
        if cur:
            batches.append(cur)
        for b in batches:
            if only and mod not in only:
                break
            if len(items) >= limit:
                break
            counter += 1
            bid = f'q{counter:04d}'
            items.append({'mod': mod, 'id': bid})
            if '--dry' in args:
                continue
            os.makedirs(os.path.join(ROOT, 'ovl', mod, 'sched'), exist_ok=True)
            for sub in ('scratch', 'nonmatching'):
                os.makedirs(os.path.join(ROOT, 'ovl', mod, 'work', bid, sub), exist_ok=True)
            with open(os.path.join(ROOT, 'ovl', mod, 'sched', bid + '.txt'), 'w') as out:
                for n, a, s, _ in b:
                    kind, path = existing(mod, n)
                    out.write(f'{n} 0x{a:08X} {s} {kind} {path}'.rstrip() + '\n')
    if '--dry' not in args:
        os.makedirs(os.path.dirname(counter_path), exist_ok=True)
        open(counter_path, 'w').write(str(counter))
    for line in summary:
        print(line)
    print(json.dumps(items))


if __name__ == '__main__':
    main()
