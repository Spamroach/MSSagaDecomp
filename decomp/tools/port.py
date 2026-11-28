"""Port decompiled functions into another overlay module that contains the same code.

Usage (from decomp/):  py -3 tools/port.py --module DST [--from SRC[,SRC...]] [NAME ...]

The overlay modules share a lot of code (emov repeats title, fmap repeats bmap, ...). For every function of
DST that is still INCLUDE_ASM and whose code equals a function already decompiled in a source module
(compared with the address fields masked), this writes a staging file ovl/DST/work/port/<NAME>.c with the
same C text. Names that carry an address (D_xxxxxxxx, func_xxxxxxxx, jtbl_xxxxxxxx) are renamed by walking
the two functions' splat asm in parallel; the declarations the function needs are copied from the source
module's header with the same renaming. Nothing is merged: run
    py -3 tools/merge.py --module DST ovl/DST/work/port/*.c
afterwards (each file is verified against DST's bytes there as usual).
"""
import glob
import hashlib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import module as MOD
import merge as M

ROOT = MOD.ROOT
ALL = ['staff', 'title', 'emov', 'sub', 'sento', 'bmap', 'fmap', 'tmap']
ADDR_NAME = re.compile(r'^(?:D|func|jtbl|lbl)_[0-9A-Fa-f]{6,8}$')


class Mod:
    def __init__(self, name):
        self.name = name
        self.dir = os.path.join(ROOT, 'ovl', name)
        b = sorted(glob.glob(os.path.join(ROOT, '..', 'extracted', 'overlays', name + '@*.bin')))[0]
        self.base = int(os.path.basename(b).split('@')[1][:8], 16)
        self.data = open(b, 'rb').read()
        self.funcs = {}                                   # name -> (addr, size)
        for bf in sorted(glob.glob(os.path.join(self.dir, 'batches', '[a-z][0-9][0-9][0-9].txt'))):
            for line in open(bf):
                n, a, s = line.split()
                self.funcs[n] = (int(a, 16), int(s))
        src = os.path.join(self.dir, 'src', name + '.c')
        self.c = open(src).read() if os.path.exists(src) else ''
        self.asm_left = set(re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\);', self.c))

    def sig(self, name):
        a, s = self.funcs[name]
        code = self.data[a - self.base:a - self.base + s]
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

    def tokens(self, name):
        """Symbols the function's asm refers to, in order."""
        p = os.path.join(self.dir, 'asm', 'nonmatchings', self.name, name + '.s')
        if not os.path.exists(p):
            return None
        out = []
        for line in open(p):
            m = re.search(r'/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$', line)
            if not m:
                continue
            op, rest = m.group(1), m.group(2)
            if op in ('jal', 'j'):
                out.append(rest.strip())
            for h in re.findall(r'%(?:hi|lo)\(([^)]+)\)', rest):
                out.append(re.split(r'\s*[+-]\s*0x', h)[0].strip())
        return out

    def definition(self, name):
        """(leading comment, text) of the function's C definition in the unit."""
        m = re.search(r'^[A-Za-z_][\w \t\*]*?\b%s\s*\([^;{]*\)\s*\{' % re.escape(name), self.c, re.M)
        if not m:
            return None
        depth, k = 0, m.end() - 1
        while True:
            ch = self.c[k]
            depth += ch == '{'
            depth -= ch == '}'
            k += 1
            if depth == 0:
                break
        head = self.c[:m.start()].rstrip('\n').split('\n')
        comment = []
        while head and (head[-1].strip().startswith(('/*', '*', '//')) or head[-1].strip().endswith('*/')):
            line = head.pop()
            if not line.startswith('/* from '):
                comment.insert(0, line)
            if line.strip().startswith('/*'):
                break
        return '\n'.join(comment), self.c[m.start():k]

    def decls(self):
        p = os.path.join(self.dir, 'include', self.name + '_decls.h')
        if not os.path.exists(p):
            return {}
        body = open(p).read().split('/* BEGIN */', 1)[-1].split('/* END */', 1)[0]
        return {M.decl_name(s): s for s in M.split_entries(body)}


def rename(text, mapping):
    if not mapping:
        return text
    return re.sub(r'\b[A-Za-z_]\w*\b', lambda m: mapping.get(m.group(0), m.group(0)), text)


def main():
    args = sys.argv[1:]
    if not MOD.NAME:
        sys.exit('use --module DST')
    sources = [m for m in ALL if m != MOD.NAME]
    if '--from' in args:
        i = args.index('--from')
        sources = args[i + 1].split(',')
        del args[i:i + 2]
    dst = Mod(MOD.NAME)
    wanted = set(args) or dst.asm_left
    srcs = [Mod(m) for m in sources if os.path.isdir(os.path.join(ROOT, 'ovl', m))]
    by_sig = {}
    for s in srcs:
        decompiled = [n for n in s.funcs if n not in s.asm_left]
        for n in decompiled:
            by_sig.setdefault(s.sig(n), (s, n))
    main_names = set(M.main_decls())
    out_dir = os.path.join(dst.dir, 'work', 'port')
    os.makedirs(out_dir, exist_ok=True)
    decl_cache = {}
    done, no_source, failed = 0, 0, []
    for name in sorted(wanted & dst.asm_left & set(dst.funcs), key=lambda n: dst.funcs[n][0]):
        hit = by_sig.get(dst.sig(name))
        if not hit:
            no_source += 1
            continue
        s, sname = hit
        d = s.definition(sname)
        ta, tb = s.tokens(sname), dst.tokens(name)
        if not d or ta is None or tb is None or len(ta) != len(tb):
            failed.append(f'{name}: no definition/asm to align in {s.name} ({sname})')
            continue
        mapping = {}
        for x, y in zip(ta, tb):
            if x != y and (ADDR_NAME.match(x) or ADDR_NAME.match(y)):
                if mapping.setdefault(x, y) != y:
                    mapping = None
                    break
        if mapping is None:
            failed.append(f'{name}: inconsistent symbol mapping from {s.name}')
            continue
        if sname != name:
            mapping[sname] = name
        comment, code = d
        sd = decl_cache.setdefault(s.name, s.decls())
        words = {n.split()[-1]: n for n in sd if n}
        need, todo = [], set(re.findall(r'\b[A-Za-z_]\w*\b', code))
        seen = set()
        while todo:
            w = todo.pop()
            if w in seen or w not in words or w in main_names or w == sname:
                continue
            seen.add(w)
            entry = sd[words[w]]
            need.append(entry)
            todo |= set(re.findall(r'\b[A-Za-z_]\w*\b', entry)) - seen
        need = M.toposort(need)
        body = '\n'.join(rename(e if e.endswith(';') or e.startswith('#') else e + ';', mapping) for e in need)
        text = (M.STAGE_HEAD + '/* decls */\n' + body + '\n/* code */\n'
                + (comment + '\n' if comment else '') + rename(code, mapping) + '\n')
        open(os.path.join(out_dir, name + '.c'), 'w').write(text)
        done += 1
    print(f'{done} staging file(s) written to ovl/{dst.name}/work/port/; '
          f'{no_source} function(s) have no decompiled twin yet; {len(failed)} could not be ported')
    for f in failed[:40]:
        print('  ' + f)


if __name__ == '__main__':
    main()
