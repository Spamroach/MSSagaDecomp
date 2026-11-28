"""Run decomp-permuter on one staging file: an automated search over source variants.

Usage (from decomp/):
    py -3 tools/permute.py [--module M] path/to/NAME.c [--time SECONDS] [-j N] [--keep]

decomp-permuter (../external/decomp/permuter/decomp-permuter-main) randomly rewrites the function
(reorders statements, adds or removes temporaries, changes types and expression shapes, ...), compiles each
variant with the real toolchain and keeps the ones whose disassembly is closer to the original. This sets
up its input directory build/permuter/<module>_<NAME>/ and runs it for --time seconds (default 600) on -j
workers (default 8):
    base.c       the staging file in its merged form, preprocessed (with a PERM_... free function body)
    target.o     the original function, assembled from splat's asm (so it has relocations like a .o)
    compile.sh   -> tools/permuter_compile.py (ee-gcc -> shortloop -> Ps2EeAs)
    settings.toml  func_name, compiler_type = "gcc", objdump_command -> tools/permuter_objdump.py
Results: the permuter prints its base score and every improvement, and writes each improved variant to
build/permuter/<module>_<NAME>/output-<score>-<n>/ (source.c = the whole preprocessed file; diff.txt).
A score of 0 means identical disassembly. Lower is better, but the score is only a guide: names of
function-owned data differ between the two sides, so it may not reach 0, and only
`tools/check.py --stage` decides whether a variant matches. Read the best variant's version of the
function, apply its idea to the staging file by hand (the generated code is machine-formatted), and check.
You can also steer the search by editing base.c with the PERM_GENERAL / PERM_RANDOMIZE macros described in
the permuter's README and running it again with --keep (which reuses the directory as it is).
"""
import os
import re
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import module as MOD
import merge as M
import check as C

ROOT = MOD.ROOT
PERM = os.path.abspath(os.path.join(ROOT, '..', 'external', 'decomp', 'permuter', 'decomp-permuter-main'))


def main():
    args = sys.argv[1:]

    def opt(name, default):
        if name in args:
            i = args.index(name)
            v = args[i + 1]
            del args[i:i + 2]
            return v
        return default

    seconds = int(opt('--time', '600'))
    jobs = opt('-j', '8')
    keep = '--keep' in args
    if keep:
        args.remove('--keep')
    path = args[0].replace(os.sep, '/')
    entries, code = M.parse_stage(os.path.join(ROOT, path))
    funcs = M.defined_functions(code)
    if not funcs:
        sys.exit('no function definition found in ' + path)
    name = funcs[-1]
    d = os.path.join(ROOT, 'build', 'permuter', f'{MOD.NAME or "main"}_{name}')
    if not keep:
        shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d, exist_ok=True)
    if not keep or not os.path.exists(os.path.join(d, 'base.c')):
        staged = os.path.join(ROOT, C.stage_form(path))
        flags = ['-E', '-P'] + ['-I' + os.path.join(ROOT, i) for i in MOD.INCLUDES] + ['-I' + ROOT]
        r = subprocess.run([C.CC] + flags + [os.path.basename(staged)], cwd=os.path.dirname(staged),
                           capture_output=True, text=True)
        if r.returncode != 0:
            sys.exit('preprocessing failed:\n' + r.stderr)
        open(os.path.join(d, 'base.c'), 'w').write(r.stdout)
    # target.o: the original function with symbolic relocations, from splat's asm
    sn = os.path.join(ROOT, 'build', 'sn', MOD.ASM, name + '.s').replace(os.sep, '/')
    if not os.path.exists(sn):
        sys.exit(f'{sn} not found: is {name} already decompiled, or not from this module?')
    tgt_s = os.path.join(d, 'target.s')
    open(tgt_s, 'w').write('.include "include/labels.inc"\n.section .text\n.set noat\n.set noreorder\n'
                           f'.include "{os.path.relpath(sn, ROOT).replace(os.sep, "/")}"\n')
    tgt_o = os.path.join(d, 'target.o')
    r = subprocess.run([C.AS, '--stdout', '-G0', '-o', tgt_o, tgt_s], cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0 or not os.path.exists(tgt_o):
        sys.exit('assembling the target failed:\n' + r.stdout + r.stderr)
    py = sys.executable.replace(os.sep, '/')
    tools = os.path.join(ROOT, 'tools').replace(os.sep, '/')
    open(os.path.join(d, 'compile.sh'), 'w', newline='\n').write(
        f'#!/bin/bash\n"{py}" "{tools}/permuter_compile.py" "$1" "$3"\n')
    open(os.path.join(d, 'settings.toml'), 'w').write(
        f'func_name = "{name}"\ncompiler_type = "gcc"\n'
        f'objdump_command = \'"{py}" "{tools}/permuter_objdump.py"\'\n')
    env = dict(os.environ, MSSAGA_PERM_NO_CPP='1')
    cmd = [sys.executable, os.path.join(PERM, 'permuter.py'), d, '-j', jobs] + args[1:]
    print(f'permuter on {name} for {seconds}s, {jobs} workers: {os.path.relpath(d, ROOT).replace(os.sep, "/")}', flush=True)
    p = subprocess.Popen(cmd, cwd=PERM, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                         errors='replace')
    import threading
    import time
    lines = []

    def pump():
        for line in p.stdout:
            line = line.rstrip()
            if re.search(r'score|improvement|error|Error|Traceback|base', line) and 'iteration' not in line:
                print(line[:300], flush=True)
            lines.append(line)

    t = threading.Thread(target=pump, daemon=True)
    t.start()
    start = time.time()
    while p.poll() is None and time.time() - start < seconds:
        time.sleep(1)
    if p.poll() is None:
        subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], capture_output=True)
    t.join(timeout=5)
    outs = sorted((int(m.group(1)), n) for n in os.listdir(d) for m in [re.match(r'output-(\d+)-\d+$', n)] if m)
    if lines and not outs:
        print('\n'.join(lines[-8:]))
    print(f'{len(outs)} improved variant(s)' + (f'; best: {os.path.relpath(os.path.join(d, outs[0][1]), ROOT).replace(os.sep, "/")}/source.c (score {outs[0][0]})' if outs else ''))


if __name__ == '__main__':
    main()
