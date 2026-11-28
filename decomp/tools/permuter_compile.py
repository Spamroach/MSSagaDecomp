"""Compile step for decomp-permuter: the same pipeline tools/check.py uses for a staging file.

Usage: py -3 tools/permuter_compile.py IN.c OUT.o      (IN.c is already preprocessed)
ee-gcc 2.95.3 SN 1.36 -O2 -G0 -> tools/shortloop.py -> Ps2EeAs. Exit code 1 if either step fails.
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import shortloop

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SN = os.path.join(ROOT, '..', 'external', 'decomp', 'compilers', 'ee-gcc2.95.3-136')
CC = os.path.join(SN, 'bin', 'ee-gcc.exe')
AS = os.path.join(SN, 'lib', 'gcc-lib', 'ee', '2.95.3', 'Ps2EeAs.exe')


def main():
    src, out = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
    asm = out + '.s'
    try:
        r = subprocess.run([CC, '-S', '-O2', '-G0', '-w', src, '-o', asm], cwd=ROOT, capture_output=True, text=True)
        if r.returncode != 0:
            sys.stderr.write(r.stderr)
            sys.exit(1)
        with open(asm) as f:
            text = f.read()
        with open(asm, 'w') as f:
            f.write(shortloop.fix(text))
        if os.path.exists(out):
            os.remove(out)
        r = subprocess.run([AS, '--stdout', '-G0', '-o', out, asm], cwd=ROOT, capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(out) or os.path.getsize(out) == 0:
            sys.stderr.write(r.stdout + r.stderr)
            sys.exit(1)
    finally:
        if os.path.exists(asm):
            os.remove(asm)


if __name__ == '__main__':
    main()
