"""Modules claimed by another worker (for example Codex): the scheduled Claude runs leave them alone.

The claims live in config/claims.txt, one module name per line, optionally followed by who claimed it:
    bmap codex
Lines starting with # are comments. tools/cycle.py does not merge or port into a claimed module (it still
verifies it and reads it as a source for ports into other modules), and tools/next_batches.py does not
hand out work in it. Delete the line to give the module back.
"""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATH = os.path.join(ROOT, 'config', 'claims.txt')


def claimed():
    out = {}
    if os.path.exists(PATH):
        for line in open(PATH):
            line = line.split('#', 1)[0].split()
            if line:
                out[line[0]] = line[1] if len(line) > 1 else 'someone else'
    return out
