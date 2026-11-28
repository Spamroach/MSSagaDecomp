"""End-to-end overlay recompilation:
  1. Ghidra headless import + analysis + export of every extracted/overlays/*.elf (tools/ghidra/run_overlays_headless.bat)
  2. point each exported TOML's `output` at recomp/overlays/<tag>/generated
  3. ps2_recomp <tag>.toml
  4. tools/namespace_overlay.py -> namespace ovl_<module>[_<base>] + overlay_functions.cpp

Run from anywhere:  py -P -E tools/recomp_overlays.py [--skip-ghidra] [tag ...]
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import namespace_overlay  # noqa: E402

RECOMP = os.path.join(ROOT, 'external', 'PS2Recomp', 'out', 'build', 'ps2xRecomp', 'Release', 'ps2_recomp.exe')


def namespace_for(module, base):
    """Top-level modules all live at 0x516A80 -> ovl_<module>; sub variants -> ovl_sub_<base>."""
    return f'ovl_{module}' if module != 'sub' else f'ovl_sub_{base[2:]}'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--skip-ghidra', action='store_true')
    ap.add_argument('tags', nargs='*')
    a = ap.parse_args()
    layout = json.load(open(os.path.join(ROOT, 'extracted', 'overlays', 'layout.json')))
    mods = [m for c in layout['configs'] for m in c['modules']]
    if not a.skip_ghidra:
        subprocess.run(['cmd', '/c', os.path.join(ROOT, 'tools', 'ghidra', 'run_overlays_headless.bat')],
                       check=True, stdout=open(os.path.join(ROOT, 'ghidra_project', 'overlays_console.log'), 'w'),
                       stderr=subprocess.STDOUT)
    index = []
    for m in mods:
        tag = m['file'][:-4]
        if a.tags and tag not in a.tags:
            continue
        d = os.path.join(ROOT, 'recomp', 'overlays', tag)
        toml = os.path.join(d, f'{tag}.toml')
        gen = os.path.join(d, 'generated')
        s = open(toml, encoding='utf-8').read()
        s = re.sub(r'^output = .*$', 'output = "' + gen.replace('\\', '/') + '"', s, count=1, flags=re.M)
        open(toml, 'w', encoding='utf-8').write(s)
        if os.path.isdir(gen):
            shutil.rmtree(gen)
        with open(os.path.join(d, 'recomp_run.log'), 'w') as log:
            r = subprocess.run([RECOMP, toml], stdout=log, stderr=subprocess.STDOUT)
        text = open(os.path.join(d, 'recomp_run.log'), errors='replace').read()
        summary = re.search(r'Warnings: (\d+), errors: (\d+)', text)
        nfuncs = re.search(r'Generated functions: (\d+)', text)
        if r.returncode != 0 or not summary or summary.group(2) != '0':
            raise SystemExit(f'{tag}: ps2_recomp failed (exit {r.returncode}), see {d}/recomp_run.log')
        ns = namespace_for(m['module'], m['base'])
        namespace_overlay.main(gen, ns)
        index.append({'tag': tag, 'module': m['module'], 'base': m['base'], 'namespace': ns,
                      'accessor': f'{ns}_functions', 'generated': os.path.relpath(gen, ROOT).replace('\\', '/'),
                      'functions': int(nfuncs.group(1)), 'warnings': int(summary.group(1))})
        print(f"{tag:26} {ns:22} functions={nfuncs.group(1):>6} warnings={summary.group(1)}")
    if not a.tags:
        json.dump(index, open(os.path.join(ROOT, 'recomp', 'overlays', 'overlays.json'), 'w'), indent=1)


if __name__ == '__main__':
    main()
