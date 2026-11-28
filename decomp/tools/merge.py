"""Merge verified staging files (work/**/*.c) into src/game.c.

Usage (from decomp/):  py -3 tools/merge.py work/batch_03/FOO.c [more files...]
                       py -3 tools/merge.py --all        # every staging file that still matches

Staging file format (see README.md):
    #include "common.h"
    /* decls */
    ...typedefs, struct definitions, extern prototypes and data declarations...
    /* code */
    ...the function definition(s)...

For each file: it must pass `check.py --stage`. Its declarations are added to include/game_decls.h
(identical declarations are skipped; a different declaration of an existing name is a conflict and the
file is not merged). Its functions replace their INCLUDE_ASM lines in src/game.c. After all files the
whole unit is checked; if that fails, src/game.c and include/game_decls.h are restored.
"""
import glob
from concurrent.futures import ThreadPoolExecutor
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# MSSAGA_TRY=<dir>: work on <dir>/game.c and <dir>/game_decls.h instead of the real files
# (tools/trymerge.py uses this so that a merge can be tried without touching the shared files).
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import module as MOD

GAME_C = os.path.join(ROOT, MOD.SRC)          # the unit and its shared header (see tools/module.py)
DECLS_H = os.path.join(ROOT, MOD.DECLS)
WORK = os.path.join(ROOT, MOD.WORK)
# What every staging file starts with.
STAGE_HEAD = '#include "common.h"\n#include "game_decls.h"\n' + (
    '#include "%s"\n' % MOD.DECLS_NAME if MOD.NAME else '')
KEYWORDS = {'struct', 'union', 'enum', 'typedef', 'extern', 'static', 'const', 'volatile', 'unsigned',
            'signed', 'int', 'char', 'short', 'long', 'float', 'double', 'void'}


def write_file(path, text, newline=None):
    """Write a file, retrying when Windows briefly refuses (a scanner or a child process still has it open)."""
    import time
    for tries in range(40):
        try:
            with open(path, 'w', newline=newline) as f:
                f.write(text)
            return
        except OSError:
            if tries == 39:
                raise
            time.sleep(0.25)


def split_statements(text):
    """Top-level declarations (ending in ';' at brace depth 0), comments stripped."""
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    text = re.sub(r'//[^\n]*', '', text)
    out, cur, depth = [], [], 0
    for ch in text:
        cur.append(ch)
        if ch == '{':
            depth += 1
        elif ch == '}':
            depth -= 1
            body = ''.join(cur)
            is_func = re.search(r'\)\s*\{', body) and not re.match(r'\s*(typedef|struct|union|enum)\b', body)
            if depth == 0 and is_func and '=' not in body[:body.index('{')]:
                out.append(' '.join(body.split()))       # a function definition: no ';' follows
                cur = []
        elif ch == ';' and depth == 0:
            s = ' '.join(''.join(cur).split())
            if s and s != ';':
                out.append(s)
            cur = []
    rest = ' '.join(''.join(cur).split())
    if rest:
        out.append(rest)
    return out


def decl_name(stmt):
    """The identifier a declaration introduces (typedef name, tag, function or object name)."""
    s = stmt.rstrip(';').strip()
    s = re.sub(r'__attribute__\s*\(\(.*?\)\)', '', s).strip()
    if s.startswith('#'):
        m = re.match(r'#\s*define\s+(\w+)', s)
        return 'macro ' + m.group(1) if m else None
    m = re.match(r'^(struct|union|enum)\s+(\w+)\s*\{', s)
    if m and not s.startswith('typedef'):
        return f'{m.group(1)} {m.group(2)}'
    if s.startswith('typedef'):
        body = re.sub(r'\{.*\}', '{}', s, flags=re.S)
        m = re.search(r'\(\s*\*\s*(\w+)\s*\)', body)       # function pointer typedef
        if m:
            return m.group(1)
        ids = re.findall(r'\b(\w+)\b', re.sub(r'\[.*?\]', '', body))
        return ids[-1] if ids else None
    m = re.match(r'^[\w\s\*]+?\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*\(', s)   # (array of) function pointer
    if m:
        return m.group(1)
    m = re.search(r'\b(\w+)\s*\(', s)                       # function prototype
    if m and m.group(1) not in KEYWORDS:
        return m.group(1)
    s2 = re.sub(r'\[.*?\]', '', s)
    s2 = re.sub(r'=.*$', '', s2)
    ids = re.findall(r'\b(\w+)\b', s2)
    return ids[-1] if ids else None


def main_decls():
    """For an overlay: the declarations of the main executable's header (read-only there)."""
    if not MOD.NAME:
        return {}
    body = open(os.path.join(ROOT, MOD.MAIN_DECLS)).read()
    body = body.split('/* BEGIN */', 1)[-1].split('/* END */', 1)[0]
    return {decl_name(s): s for s in split_entries(body)}


def read_decls():
    if not os.path.exists(DECLS_H):
        return {}
    body = open(DECLS_H).read()
    body = body.split('/* BEGIN */', 1)[-1].split('/* END */', 1)[0]
    return {decl_name(s): s for s in split_entries(body)}


def toposort(entries):
    """Order declarations so that each comes after the declarations whose names it uses (stable)."""
    word = {}
    for k, s in enumerate(entries):
        n = decl_name(s)
        if n:
            word.setdefault(n.split()[-1], k)
    deps = []
    for k, s in enumerate(entries):
        body = s
        if s.startswith('#'):
            body = re.sub(r'^#\s*define\s+\w+', '', s)
        ids = set(re.findall(r'\b[A-Za-z_]\w*\b', body))
        deps.append(sorted(word[i] for i in ids if i in word and word[i] != k))
    out, state = [], [0] * len(entries)

    def visit(k):
        stack = [(k, iter(deps[k]))]
        state[k] = 1
        while stack:
            node, it = stack[-1]
            for d in it:
                if state[d] == 0:
                    state[d] = 1
                    stack.append((d, iter(deps[d])))
                    break
            else:
                stack.pop()
                state[node] = 2
                out.append(entries[node])

    for k in range(len(entries)):
        if state[k] == 0:
            visit(k)
    return out


def write_decls(decls_in_order, path=None):
    decls_in_order = toposort(list(decls_in_order))
    guard = MOD.DECLS_NAME.upper().replace('.', '_')
    lines = ['#ifndef ' + guard, '#define ' + guard, '',
             '/* Declarations shared by the decompiled game code (maintained by tools/merge.py; edit freely,',
             ' * but keep one declaration per name). */', '']
    if MOD.NAME:
        lines += ['#include "game_decls.h"', '']
    lines += ['/* BEGIN */']
    lines += [s if s.endswith(';') or s.startswith('#') else s + ';' for s in decls_in_order]
    lines += ['/* END */', '', '#endif', '']
    write_file(path or DECLS_H, '\n'.join(lines))


def split_entries(text):
    """The decls section as ordered entries: preprocessor directives (whole lines) and declarations."""
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    text = re.sub(r'//[^\n]*', '', text)
    out, chunk, lines, i = [], [], text.split('\n'), 0
    while i < len(lines):
        line = lines[i]
        if line.lstrip().startswith('#') and ''.join(chunk).count('{') == ''.join(chunk).count('}'):
            out += split_statements('\n'.join(chunk))
            chunk = []
            d = line.strip()
            while d.endswith('\\') and i + 1 < len(lines):
                i += 1
                d = d[:-1].rstrip() + ' ' + lines[i].strip()
            out.append(d)
        else:
            chunk.append(line)
        i += 1
    return out + split_statements('\n'.join(chunk))


def parse_stage(path):
    text = open(path).read()
    if '/* decls */' not in text or '/* code */' not in text:
        raise ValueError('missing /* decls */ or /* code */ marker')
    head, rest = text.split('/* decls */', 1)
    decls, code = rest.split('/* code */', 1)
    return split_entries(decls), code.strip() + '\n'


def signature(code, name):
    """`extern <definition's own prototype>;` for a function defined in code."""
    m = re.search(r'^([A-Za-z_][\w\s\*]*?\b%s\s*\([^;{]*\))\s*\{' % re.escape(name), code, re.M)
    if not m:
        return None
    sig = ' '.join(m.group(1).split())
    sig = re.sub(r'^static\s+', '', sig)
    return 'extern ' + sig + ';'


def defined_functions(code):
    return re.findall(r'^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;{]*\)\s*\{', code, re.M)


TYPE_WORDS = KEYWORDS | {'s8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64', 'u128'}


def strip_param_names(stmt):
    """Function prototypes compare equal whatever their parameter names are."""
    m = re.match(r'^(.*?\b\w+\s*)\((.*)\)\s*;?$', stmt, re.S)
    if not m or stmt.lstrip().startswith('typedef') or '{' in stmt:
        return stmt
    params, depth, cur = [], 0, ''
    for ch in m.group(2):
        if ch == ',' and depth == 0:
            params.append(cur); cur = ''
            continue
        depth += ch in '([' ; depth -= ch in ')]'
        cur += ch
    params.append(cur)
    out = []
    for prm in params:
        prm = prm.strip()
        pm = re.match(r'^(.*[\s\*])(\w+)(\s*\[[^\]]*\])?$', prm)
        if pm and pm.group(2) not in TYPE_WORDS and pm.group(1).strip():
            prm = (pm.group(1) + (pm.group(3) or '')).strip()
        out.append(' '.join(prm.replace('*', ' * ').split()))
    return m.group(1).strip() + '(' + ', '.join(out) + ');'


def norm(s):
    s = ' '.join(s.replace(' ;', ';').split())
    if not s.startswith('#'):
        s = re.sub(r'^extern\s+', '', s)
        if not s.endswith(';'):
            s += ';'
    return strip_param_names(s)


def override(order, over):
    """Replace shared declarations by the given ones: (new header order, declarations to append).

    A replaced declaration that later shared declarations use (a type) keeps its place; any other
    (a data object, which may need types the file itself adds) moves to the end, after the file's own.
    """
    by_name = {decl_name(s): k for k, s in enumerate(order)}
    out = list(order)
    for n, want in over:
        out[by_name[n]] = want
    return out, []


def stage_ok(rel):
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'check.py'), '--stage', rel],
                       cwd=ROOT, capture_output=True, text=True)
    return r.returncode == 0


def culprits(log, game, decl_src):
    """Staging files that the failed full check points at."""
    bad = set()
    marks = [(game[:m.start()].count('\n') + 1, m.group(1)) for m in re.finditer(r'/\* from (\S+) \*/', game)]
    func_file = {}
    for line_no, rel in marks:
        func_file[os.path.splitext(os.path.basename(rel))[0]] = rel
    hdr = open(DECLS_H).read().split('\n')
    src_lines = game.split('\n')
    for line in log.splitlines():
        if 'warning:' in line or 'previous declaration' in line:
            continue
        m = re.match(re.escape(MOD.SRC) + r':(\d+): ', line)
        if m:
            n = int(m.group(1))
            owner = [rel for ln, rel in marks if ln <= n]
            if owner:
                bad.add(owner[-1])
            # The error may be in older code that calls a function merged in this pass with another
            # prototype: blame the staging files of the functions the message and the line name.
            words = set(re.findall(r'[A-Za-z_]\w*', line))
            if n <= len(src_lines):
                words |= set(re.findall(r'[A-Za-z_]\w*', src_lines[n - 1]))
            if n + 1 <= len(src_lines) and n >= 2:
                words |= set(re.findall(r'[A-Za-z_]\w*', src_lines[n - 2]))
            for w in words:
                if w in func_file:
                    bad.add(func_file[w])
            continue
        m = re.match(re.escape(MOD.DECLS) + r':(\d+): ', line)
        if m:
            name = decl_name(hdr[int(m.group(1)) - 1]) if int(m.group(1)) <= len(hdr) else None
            if name in decl_src:
                bad.add(decl_src[name])
            continue
        m = re.search(r'functions that differ: (.*)$', line)
        if m:
            for n in m.group(1).split(', '):
                if n in func_file:
                    bad.add(func_file[n])
    return bad


def attempt(files, ok, exclude, base_game, base_decls):
    """One merge pass. Returns (game text, decl order, merged, skipped, decl_src)."""
    game = base_game
    decls = dict(base_decls)
    order = list(decls.values())
    decl_src = {}
    merged, skipped = [], []
    parsed = {}
    for f in files:
        rel = os.path.relpath(f, ROOT).replace('\\', '/')
        if not ok[f]:
            skipped.append((rel, 'does not match'))
            continue
        try:
            parsed[f] = parse_stage(f)
        except ValueError as e:
            skipped.append((rel, str(e)))
    # The definitions are the authority for the prototypes of the functions of this unit.
    protos = {}
    merged_already = set(defined_functions(base_game))   # the unit's own definition wins over a stale staging file
    for f, (_, code) in parsed.items():
        for n in defined_functions(code):
            sig = signature(code, n)
            if sig and n not in protos and n not in merged_already:
                protos[n] = sig
    tmp_dir = os.path.join(WORK, '_merge_tmp')
    os.makedirs(tmp_dir, exist_ok=True)
    # (A definition's prototype replaces a caller's guess in the header only when that definition is
    # merged: it is then one of the file's own declarations and goes through the override trial below.)
    seen_funcs = set()
    unit_funcs = set(defined_functions(base_game))
    main_names = set(main_decls())
    for f in files:
        if f not in parsed:
            continue
        rel = os.path.relpath(f, ROOT).replace('\\', '/')
        if rel in exclude:
            skipped.append((rel, exclude[rel]))
            continue
        new_decls, code = parsed[f]
        funcs = defined_functions(code)
        missing = [n for n in funcs if MOD.INCLUDE_ASM_FMT % n not in game]
        if not funcs or missing:
            if funcs and all(n in seen_funcs for n in funcs):
                continue                      # a second staging file of a function merged in this pass
            skipped.append((rel, f'no INCLUDE_ASM line for {", ".join(missing) or "(no function found)"}'))
            continue
        conflicts, add, over = [], [], []
        cand = list(new_decls)
        for n in funcs:                       # make sure the function's own prototype is shared
            if n in protos:
                cand.append(protos[n])
        for s in cand:
            n = decl_name(s)
            if n is None:
                continue
            want = s
            if n in protos and not s.startswith('#'):
                if norm(protos[n]) != norm(s):
                    conflicts.append(f'{n}: definition "{protos[n]}" vs "{s}"')
                want = protos[n]
            if n in main_names:
                continue                      # declared by the main executable's header
            if n in decls and n in unit_funcs and n not in protos:
                continue                      # game.c defines it: its prototype there is the authority
            if n in decls:
                if norm(decls[n]) != norm(want):
                    conflicts.append(f'{n}: "{decls[n]}" vs "{want}"')
                    over.append((n, want))
            elif all(n != a for a, _ in add):
                add.append((n, want))
        if conflicts:
            # Try the file with the shared declarations instead of its own.
            write_decls(order)
            tmp = os.path.join(tmp_dir, os.path.basename(f))
            body = '\n'.join(s if s.endswith(';') or s.startswith('#') else s + ';' for _, s in add)
            open(tmp, 'w').write(STAGE_HEAD + '/* decls */\n' + body
                                 + '\n/* code */\n' + code)
            good = stage_ok(os.path.relpath(tmp, ROOT).replace('\\', '/'))
            os.remove(tmp)
            if not good:
                # Then try the file's own declarations in place of the shared ones (a struct that
                # this function knows more fields of); every function merged so far must still match.
                d2 = dict(decls)
                o2, tail = override(order, over)
                for n, want in over:
                    d2[n] = want
                for n, s in add:
                    d2[n] = s
                    decl_src[n] = rel
                o2 = o2 + [s for _, s in add] + tail
                add = []
                g2 = game
                for n in funcs:
                    line = MOD.INCLUDE_ASM_FMT % n
                    g2 = g2.replace(line, code.rstrip('\n'), 1) if n == funcs[0] else g2.replace(line, '')
                write_decls(o2)
                inc = '#include "%s"' % MOD.DECLS_NAME
                if inc not in g2:
                    g2 = g2.replace('#include "common.h"', '#include "common.h"' + chr(10) + inc, 1)
                write_file(GAME_C, g2, newline='')
                r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'check.py')], cwd=ROOT,
                                   capture_output=True, text=True)
                if r.returncode != 0:
                    why = [l for l in (r.stdout + r.stderr).splitlines()
                           if 'warning' not in l and 'In function' not in l and 'At top level' not in l]
                    skipped.append((rel, 'declaration conflict ' + ' | '.join(conflicts)
                                    + ' ## with its declarations: ' + ' / '.join(why[:3])))
                    continue
                order, decls = o2, d2
                print(f'{rel}: its declaration of {", ".join(n for n, _ in over)} replaces the shared one', flush=True)
        for n, s in add:
            decls[n] = s
            order.append(s)
            decl_src[n] = rel
        for n in funcs:
            line = MOD.INCLUDE_ASM_FMT % n
            if n == funcs[0]:
                game = game.replace(line, f'/* from {rel} */\n' + code.rstrip('\n'))
            else:
                game = game.replace(line + '\n\n', '').replace(line, '')
            seen_funcs.add(n)
        merged.append(rel)
    return game, order, merged, skipped, decl_src


def main():
    args = sys.argv[1:]
    files = sorted(glob.glob(os.path.join(WORK, '**', '*.c'), recursive=True)) if '--all' in args else args
    files = [os.path.abspath(f) for f in files]
    files = [f for f in files if os.sep + 'scratch' + os.sep not in f and os.sep + '_merge_tmp' + os.sep not in f]
    base_game = open(GAME_C, newline='').read()
    backup_h = open(DECLS_H).read() if os.path.exists(DECLS_H) else None
    base_decls = read_decls()

    tmp_dir = os.path.join(WORK, '_merge_tmp')
    os.makedirs(tmp_dir, exist_ok=True)

    def rel_ok(f):
        return stage_ok(os.path.relpath(f, ROOT).replace(os.sep, '/'))

    with ThreadPoolExecutor(8) as pool:      # the per-file checks are independent; the merge is serial
        ok = dict(zip(files, pool.map(rel_ok, files)))

    def restore():
        write_file(GAME_C, base_game, newline='')
        if backup_h is None:
            os.remove(DECLS_H)
        else:
            write_file(DECLS_H, backup_h)

    exclude = {}
    skipped = []
    for rnd in range(40):
        restore()                            # every pass starts from the same header
        game, order, merged, skipped, decl_src = attempt(files, ok, exclude, base_game, base_decls)
        if not merged:
            restore()
            print('nothing merged')
            break
        write_decls(order)
        inc = '#include "%s"' % MOD.DECLS_NAME
        if inc not in game:
            game = game.replace('#include "common.h"', '#include "common.h"\n' + inc, 1)
        write_file(GAME_C, game, newline='')
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'check.py')], cwd=ROOT,
                           capture_output=True, text=True)
        log = r.stdout + r.stderr
        if r.returncode == 0:
            print(r.stdout.strip().splitlines()[-1])
            print(f'merged {len(merged)} file(s)')
            break
        fail = os.path.join(ROOT, 'build', 'merge_failed')      # keep the rejected candidate for diagnosis
        os.makedirs(fail, exist_ok=True)
        shutil.copy(GAME_C, fail)
        shutil.copy(DECLS_H, fail)
        open(os.path.join(fail, f'check{rnd}.log'), 'w').write(log)
        bad = culprits(log, game, decl_src) - set(exclude)
        if not bad:
            restore()
            print(log[-3000:])
            print('full check failed and no staging file could be blamed: '
                  'src/game.c and include/game_decls.h restored')
            sys.exit(1)
        for b in bad:
            exclude[b] = 'breaks the combined unit (see build/merge_failed/check%d.log)' % rnd
        print(f'round {rnd}: full check failed, setting aside {len(bad)} file(s)', flush=True)
    else:
        restore()
        print('gave up: src/game.c and include/game_decls.h restored')
        sys.exit(1)
    for rel, why in skipped:
        print(f'skipped {rel}: {why}')


if __name__ == '__main__':
    main()
