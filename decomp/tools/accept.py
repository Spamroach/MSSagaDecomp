"""Accept a function as readable C that does not match the original byte for byte.

Usage (from decomp/):
    py -3 tools/accept.py --module MOD NAME [draft.c] [--note "text"]
    py -3 tools/accept.py --list

The user decided (2026-12-05) that a function which still differs after one hard attempt (the workflow's
Escalate stage) is kept as readable, non-matching C instead of blocking the rest. Such a function is NOT
merged into the module's unit (the unit keeps its INCLUDE_ASM line, so tools/check.py still proves every
merged byte). Its draft is copied to ovl/MOD/nonmatching/NAME.c (nonmatching/NAME.c for the main
executable) and listed in config/nonmatching.txt:

    MOD NAME 0xADDR ORIGINAL_SIZE BUILT_SIZE WORDS_DIFFERENT note

tools/next_batches.py stops handing the function out and tools/cycle.py counts it in its own column.
The draft must compile with the project's compiler in staged form, must not use asm tricks, and must not
already match (a matching file is merged with tools/merge.py instead). Without a draft path the newest
draft of that name under the module's work/ directories is taken.
"""
import glob
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIST = os.path.join(ROOT, 'config', 'nonmatching.txt')
HEADER = ('# Functions kept as readable C that does not match byte for byte (see tools/accept.py).\n'
          '# MOD NAME 0xADDR ORIGINAL_SIZE BUILT_SIZE WORDS_DIFFERENT note\n')


def accepted():
    """{(mod, name): fields} for every accepted function. mod is 'main' for the main executable."""
    out = {}
    if os.path.exists(LIST):
        for line in open(LIST):
            f = line.split('#', 1)[0].split(None, 6)
            if len(f) >= 6:
                out[(f[0], f[1])] = f
    return out


def names(mod):
    return {n for (m, n) in accepted() if m == mod}


def mod_dir(mod):
    return ROOT if mod == 'main' else os.path.join(ROOT, 'ovl', mod)


def find_draft(mod, name):
    work = os.path.join(mod_dir(mod), 'work')
    hits = []
    for pat in ('*/nonmatching/%s.c', '*/%s.c', '*/esc_*/%s.c', '*/esc_*/%s.c.txt'):
        hits += glob.glob(os.path.join(work, pat % name))
    hits = [p for p in hits if os.sep + '_merge_tmp' + os.sep not in p]
    return max(hits, key=os.path.getmtime) if hits else None


def main():
    args = sys.argv[1:]
    if '--list' in args:
        for f in accepted().values():
            print(' '.join(f))
        return
    mod = args[args.index('--module') + 1] if '--module' in args else 'main'
    note = args[args.index('--note') + 1] if '--note' in args else ''
    skip = {'--module', '--note'}
    rest = [a for k, a in enumerate(args) if a not in skip and (k == 0 or args[k - 1] not in skip)]
    if not rest:
        sys.exit(__doc__)
    name = rest[0]
    draft = rest[1] if len(rest) > 1 else find_draft(mod, name)
    if not draft or not os.path.isfile(draft):
        sys.exit(f'{name}: no draft found')
    text = open(draft, encoding='utf-8', errors='replace').read()
    if re.search(r'__asm__|\basm\s*\(', text):
        sys.exit(f'{name}: {draft} uses inline asm or register pinning; not accepted')
    unit = ''.join(open(p, encoding='utf-8', errors='replace').read()
                   for p in glob.glob(os.path.join(mod_dir(mod), 'src', '*.c')))
    if not re.search(r'INCLUDE_ASM\("[^"]+", %s\);' % re.escape(name), unit):
        sys.exit(f'{name}: not an INCLUDE_ASM function of {mod} (already merged, or wrong name)')
    tmp_dir = os.path.join(ROOT, 'build', 'accept_tmp')
    os.makedirs(tmp_dir, exist_ok=True)
    tmp = os.path.join(tmp_dir, name + '.c')
    shutil.copyfile(draft, tmp)
    env = dict(os.environ)
    env.pop('MSSAGA_TRY', None)
    env.pop('MSSAGA_MODULE', None)
    cmd = [sys.executable, 'tools/check.py'] + ([] if mod == 'main' else ['--module', mod]) + ['--stage', tmp]
    r = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True)
    out = r.stdout + r.stderr
    m = re.search(r'^%s: (MATCH|DIFF) \((\d+) bytes at 0x([0-9A-Fa-f]+)\)(.*)$' % re.escape(name), out, re.M)
    if not m:
        sys.exit(f'{name}: the draft does not build in staged form:\n' + out[-1500:])
    if m.group(1) == 'MATCH' and r.returncode == 0:
        sys.exit(f'{name}: the draft matches; merge it with tools/merge.py instead')
    built = int(m.group(2))
    w = re.search(r'(\d+) of \d+ instruction words differ', m.group(4))
    o = re.search(r'the original (\d+)', m.group(4))
    words = w.group(1) if w else '0'
    osize = int(o.group(1)) if o else built
    dest_dir = os.path.join(mod_dir(mod), 'nonmatching')
    os.makedirs(dest_dir, exist_ok=True)
    shutil.copyfile(draft, os.path.join(dest_dir, name + '.c'))
    rows = accepted()
    rows[(mod, name)] = [mod, name, '0x' + m.group(3).upper(), str(osize), str(built), words] + ([note] if note else [])
    with open(LIST, 'w') as f:
        f.write(HEADER)
        for key in sorted(rows):
            f.write(' '.join(rows[key]).rstrip() + '\n')
    print(f'{mod} {name}: accepted as non-matching C ({built} bytes built, original {osize}, {words} words differ in place)')


if __name__ == '__main__':
    main()
