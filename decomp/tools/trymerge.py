"""Try a merge without touching the shared files.

Usage (from decomp/):  py -3 tools/trymerge.py work/b065/*.c [more staging files...]

Copies src/game.c and include/game_decls.h into build/try/<pid>/, runs tools/merge.py on the given
staging files there and prints its report (which files merged, which were skipped and why). The private
copy is deleted afterwards; add --keep to leave it (its path is printed) and look at the merged result.
"""
import glob
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import module as MOD


def main():
    args = [a for a in sys.argv[1:] if a != '--keep']
    files = []
    for a in args:
        files += sorted(glob.glob(a)) or [a]
    rel = f'build/try/{os.getpid()}'
    d = os.path.join(ROOT, rel)
    os.makedirs(d, exist_ok=True)
    shutil.copy(os.path.join(ROOT, MOD.SRC), d)
    shutil.copy(os.path.join(ROOT, MOD.DECLS), d)
    env = dict(os.environ, MSSAGA_TRY=rel)
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'merge.py')] + files, cwd=ROOT, env=env,
                       capture_output=True, text=True)
    out = [l for l in (r.stdout + r.stderr).splitlines() if 'warning:' not in l and 'In function' not in l]
    print('\n'.join(out))
    if '--keep' in sys.argv:
        print(f'kept: {rel}/game.c and {rel}/game_decls.h')
    else:
        shutil.rmtree(d, ignore_errors=True)
        for p in glob.glob(os.path.join(ROOT, 'build', f'build_try_{os.getpid()}_game.*')):
            os.remove(p)


if __name__ == '__main__':
    main()
