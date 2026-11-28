"""Recompile the main ELF: point recomp/config/mssaga.toml at recomp/generated, run ps2_recomp, then
widen the function table over dll_buf (tools/extend_function_table.py).

Run after re-exporting the Ghidra function map (tools/ghidra/run_headless.bat, or a -process run with
FillCodeGaps.java + ExportPS2FunctionsHeadless.java), which rewrites the TOML.
Usage:  py -P -E tools/recomp_main.py
"""
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import extend_function_table  # noqa: E402
import patch_main_imports  # noqa: E402
import fix_delay_slot_splits  # noqa: E402

RECOMP = os.path.join(ROOT, 'external', 'PS2Recomp', 'out', 'build', 'ps2xRecomp', 'Release', 'ps2_recomp.exe')


def main():
    toml = os.path.join(ROOT, 'recomp', 'config', 'mssaga.toml')
    gen = os.path.join(ROOT, 'recomp', 'generated')
    s = open(toml, encoding='utf-8').read()
    s = re.sub(r'^output = .*$', 'output = "' + gen.replace('\\', '/') + '"', s, count=1, flags=re.M)
    # Drop stub bindings listed in recomp/config/unbind_stubs.txt (only within the `stubs = [...]` list).
    unbind_path = os.path.join(ROOT, 'recomp', 'config', 'unbind_stubs.txt')
    names = [l.strip() for l in open(unbind_path) if l.strip() and not l.startswith('#')]
    i = s.index('stubs = [')
    j = s.index(']', i)
    block = s[i:j]
    removed = 0
    for name in names:
        block, k = re.subn(r'\n\s*"' + re.escape(name) + r'@0x[0-9A-Fa-f]+",?', '', block)
        removed += k
    s = s[:i] + block + s[j:]
    open(toml, 'w', encoding='utf-8').write(s)
    # PS2Recomp also auto-binds any function whose *name* matches a runtime handler, so rename those
    # functions in the Ghidra map too (the ELF itself has no symbols; names come only from this CSV).
    csv_path = os.path.join(ROOT, 'recomp', 'config', 'mssaga_functions.csv')
    lines = open(csv_path, encoding='utf-8').read().split('\n')
    renamed = 0
    for idx, line in enumerate(lines):
        name, sep, rest = line.partition(',')
        if sep and name in names:
            lines[idx] = 'mssaga_' + name + ',' + rest
            renamed += 1
    open(csv_path, 'w', encoding='utf-8').write('\n'.join(lines))
    print(f'unbound {removed} stub binding(s), renamed {renamed} map entr(y/ies) from recomp/config/unbind_stubs.txt')
    # Functions that end on a branch whose delay slot starts the next function (NOTES.md item 21).
    extended = fix_delay_slot_splits.fix(csv_path, os.path.join(ROOT, 'disc_extracted', 'SLUS_212.70'))
    print(f'extended {len(extended)} function(s) over a split delay slot')
    # Generate into a staging folder and copy over only files whose contents changed, so MSBuild
    # recompiles just those (a full rebuild of the ~35k generated files takes ~35 minutes).
    final_gen = gen
    gen = gen + '.staging'
    if os.path.isdir(gen):
        shutil.rmtree(gen)
    s = open(toml, encoding='utf-8').read()
    s = re.sub(r'^output = .*$', 'output = "' + gen.replace('\\', '/') + '"', s, count=1, flags=re.M)
    open(toml, 'w', encoding='utf-8').write(s)
    log_path = os.path.join(ROOT, 'recomp', 'recomp_run.log')
    with open(log_path, 'w') as log:
        r = subprocess.run([RECOMP, toml], stdout=log, stderr=subprocess.STDOUT)
    text = open(log_path, errors='replace').read()
    m = re.search(r'Warnings: (\d+), errors: (\d+)', text)
    n = re.search(r'Generated functions: (\d+)', text)
    if r.returncode != 0 or not m or m.group(2) != '0':
        raise SystemExit(f'ps2_recomp failed (exit {r.returncode}); see {log_path}')
    print(f'main ELF: functions={n.group(1)} warnings={m.group(1)}')
    extend_function_table.main(os.path.join(gen, 'register_functions.cpp'))
    missing = patch_main_imports.main(os.path.join(ROOT, 'disc_extracted', 'SLUS_212.70'), gen)
    if missing:
        raise SystemExit(f'SNR1 import sites not found in generated code: {missing}')
    sync_tree(gen, final_gen)
    shutil.rmtree(gen)
    s = open(toml, encoding='utf-8').read()
    s = re.sub(r'^output = .*$', 'output = "' + final_gen.replace('\\', '/') + '"', s, count=1, flags=re.M)
    open(toml, 'w', encoding='utf-8').write(s)


def sync_tree(src, dst):
    """Mirror src into dst, rewriting only files whose bytes differ (keeps timestamps of the rest)."""
    import filecmp
    os.makedirs(dst, exist_ok=True)
    changed = added = removed = 0
    src_files = set()
    for dirpath, _dirs, files in os.walk(src):
        rel = os.path.relpath(dirpath, src)
        os.makedirs(os.path.join(dst, rel), exist_ok=True)
        for name in files:
            relname = os.path.normpath(os.path.join(rel, name))
            src_files.add(relname)
            a = os.path.join(src, relname)
            b = os.path.join(dst, relname)
            if not os.path.exists(b):
                shutil.copy2(a, b)
                added += 1
            elif not filecmp.cmp(a, b, shallow=False):
                shutil.copyfile(a, b)
                changed += 1
    for dirpath, _dirs, files in os.walk(dst):
        rel = os.path.relpath(dirpath, dst)
        for name in files:
            relname = os.path.normpath(os.path.join(rel, name))
            if relname not in src_files:
                os.remove(os.path.join(dst, relname))
                removed += 1
    print(f'generated code synced: {changed} changed, {added} added, {removed} removed')


if __name__ == '__main__':
    main()
