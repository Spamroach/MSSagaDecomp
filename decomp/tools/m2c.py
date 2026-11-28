"""First-draft C for one function with m2c:  py -3 tools/m2c.py NAME [extra m2c args]

Reads asm/nonmatchings/game/NAME.s (splat's unmodified asm) and passes include/common.h +
include/game_decls.h (preprocessed with the SN compiler) as context, so known types and prototypes are used.
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import module as MOD
import merge as M
M2C = os.path.join(ROOT, '..', 'external', 'decomp', 'm2c', 'm2c.py')
CC = os.path.join(ROOT, '..', 'external', 'decomp', 'compilers', 'ee-gcc2.95.3-136', 'bin', 'ee-gcc.exe')


def main():
    name = sys.argv[1]
    asm = os.path.join(ROOT, MOD.ASM, name + '.s')
    if not os.path.exists(asm):
        sys.exit(f'{asm} not found (already decompiled, or not a game function)')
    args = [sys.executable, M2C, '-t', 'mipsee-gcc-c', asm] + sys.argv[2:]
    build = os.path.join(ROOT, 'build')
    os.makedirs(build, exist_ok=True)
    # Jump tables of a switch: m2c needs them as rodata with label operands. Read them from the image.
    text = open(asm).read()
    # (In the overlays splat does not see the tables, so the case labels are added to a copy of the asm.)
    insns = set(re.findall(r'/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/', text))
    jt = os.path.join(build, f'm2c_jtbl_{os.getpid()}.s')
    fn = os.path.join(build, f'm2c_fn_{os.getpid()}.s')
    rodata, targets = [], set()
    for tbl in sorted(set(re.findall(r'jtbl_([0-9A-F]{8})', text))):
        a, rows = int(tbl, 16), []
        while True:
            w = MOD.read_image(a, 4)
            v = '%08X' % int.from_bytes(w, 'little') if len(w) == 4 else ''
            if v not in insns:
                break
            rows.append(f'    .word .L{v}')
            targets.add(v)
            a += 4
        if rows:
            rodata += [f'dlabel jtbl_{tbl}'] + rows + ['']
    if rodata:
        out = []
        for line in text.split('\n'):
            m = re.match(r'\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/', line)
            if m and m.group(1) in targets and not (out and out[-1].strip().startswith(f'.L{m.group(1)}')):
                out.append(f'  .L{m.group(1)}:')
            out.append(line)
        open(fn, 'w').write('\n'.join(out))
        open(jt, 'w').write('.section .rodata\n\n' + '\n'.join(rodata))
        args[args.index(asm)] = fn
        args.insert(args.index(fn) + 1, jt)
    src = os.path.join(build, f'm2c_ctx_in_{os.getpid()}.c')
    ctx = os.path.join(build, f'm2c_ctx_{os.getpid()}.c')
    with open(src, 'w') as f:
        f.write(M.STAGE_HEAD)
    pre = subprocess.run([CC, '-E', '-P', '-DM2CTX'] + ['-I' + d for d in MOD.INCLUDES] + [src], cwd=ROOT, capture_output=True, text=True)
    if pre.returncode == 0:
        with open(ctx, 'w') as f:
            # m2c assumes a 32-bit long; with this compiler long is 64 bits
            f.write(re.sub(r'(?<!long )\blong\b(?! long)', 'long long', pre.stdout))
        args += ['--context', ctx]
    r = subprocess.run(args, capture_output=True, text=True)
    for p in (src, ctx, jt, fn, ctx + '.m2c'):
        if os.path.exists(p):
            os.remove(p)
    sys.stdout.write(r.stdout)
    sys.stderr.write(r.stderr)
    sys.exit(r.returncode)


if __name__ == '__main__':
    main()
