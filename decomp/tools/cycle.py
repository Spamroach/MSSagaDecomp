"""One merge-and-port cycle over every module, then the full verification and a progress table.

Usage (from decomp/):  py -3 tools/cycle.py [--no-merge]

1. `merge.py --module M --all` for every overlay (takes whatever staging files match and merge).
2. `port.py --module M` + merge of the ported files, repeated while it makes progress (decompiling a
   function in one module unlocks its copies in the others).
3. `check.py` for the main executable and every overlay: each must print OK.
Writes the table to PROGRESS.md and prints it. Exit code 1 if any module does not verify.
"""
import datetime
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import accept
import claims

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODS = ['staff', 'title', 'emov', 'sub', 'sento', 'bmap', 'fmap', 'tmap']
PY = sys.executable


def run(args, mod=None):
    env = dict(os.environ)
    env.pop('MSSAGA_TRY', None)
    if mod:
        env['MSSAGA_MODULE'] = mod
    else:
        env.pop('MSSAGA_MODULE', None)
    r = subprocess.run([PY] + args, cwd=ROOT, env=env, capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr


def status(mod):
    code, out = run(['tools/check.py'], mod)
    last = [l for l in out.splitlines() if re.match(r'(OK|MISMATCH): ', l)]
    m = re.match(r'(OK|MISMATCH): (\d+)/(\d+) functions decompiled and matching \((\d+)/(\d+) bytes', last[-1]) if last else None
    if not m:
        return False, 0, 0, 0, 0
    return m.group(1) == 'OK' and code == 0, int(m.group(2)), int(m.group(3)), int(m.group(4)), int(m.group(5))


def merged_count(out):
    m = re.search(r'merged (\d+) file', out)
    return int(m.group(1)) if m else 0


def main():
    log = []
    taken = claims.claimed()          # modules another worker owns: verified, never written
    for mod, who in taken.items():
        log.append(f'{mod}: claimed by {who} (config/claims.txt): not merged or ported into')
    if '--no-merge' not in sys.argv:
        for mod in [m for m in MODS if m not in taken]:
            _, out = run(['tools/merge.py', '--all'], mod)
            n = merged_count(out)
            if n:
                log.append(f'{mod}: merged {n} staged file(s)')
        for rnd in range(6):
            progress = 0
            for mod in [m for m in MODS if m not in taken]:
                port_dir = os.path.join(ROOT, 'ovl', mod, 'work', 'port')
                for p in glob.glob(os.path.join(port_dir, '*.c')):
                    os.remove(p)
                run(['tools/port.py'], mod)
                files = sorted(glob.glob(os.path.join(port_dir, '*.c')))
                if not files:
                    continue
                _, out = run(['tools/merge.py'] + [os.path.relpath(f, ROOT) for f in files], mod)
                n = merged_count(out)
                if n:
                    log.append(f'{mod}: ported {n} function(s) (round {rnd + 1})')
                progress += n
            if not progress:
                break
    rows, all_ok, tf, tb, df, db, tk = [], True, 0, 0, 0, 0, 0
    for mod in [None] + MODS:
        ok, f, nf, b, nb = status(mod)
        kept = len(accept.names(mod or 'main'))
        all_ok &= ok
        df, tf, db, tb, tk = df + f, tf + nf, db + b, tb + nb, tk + kept
        rows.append(f'| {mod or "main executable"} | {"OK" if ok else "**MISMATCH**"} | {f} / {nf} | {kept} | {b} / {nb} | {100.0 * b / max(1, nb):.1f}% |')
    rows.append(f'| **total** | {"OK" if all_ok else "**MISMATCH**"} | {df} / {tf} | {tk} | {db} / {tb} | {100.0 * db / max(1, tb):.1f}% |')
    table = ['| Module | Verified | Matching functions | Non-matching C | Code bytes | Done |', '|---|---|---|---|---|---|'] + rows
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    text = (f'# MS Saga decompilation progress\n\nLast cycle: {stamp} (written by `tools/cycle.py`). Counts include each '
            f'module\'s libgcc/SDK objects. "Non-matching C" are functions kept as readable C that does not match byte '
            f'for byte (`config/nonmatching.txt`, `tools/accept.py`); they are not in the matching counts.\n\n'
            + '\n'.join(table) + '\n')
    open(os.path.join(ROOT, 'PROGRESS.md'), 'w').write(text)
    print('\n'.join(log))
    print('\n'.join(table))
    sys.exit(0 if all_ok else 1)


if __name__ == '__main__':
    main()
