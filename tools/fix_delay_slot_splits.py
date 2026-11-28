"""Extend functions whose last instruction is a branch/jump with its delay slot outside the function.

Ghidra (and FillCodeGaps) split code at every jump target, so a fragment can end on a branch whose
delay slot is the first instruction of the next fragment. PS2Recomp then drops the delay slot and, on
the fall-through path, leaves pc at branch+8, which is no function entry: the scheduler reported
`guest-branch:missing-target` and the thread went dormant (MS Saga's main thread hung in the memcpy
fragment entry_00152da0 whenever it copied >= 64 bytes). Extending such a function to the end of the
function that follows it keeps the delay slot and the fall-through inside one recompiled body;
overlapping function bodies are fine (the code is simply duplicated).

Usage: py -3 tools/fix_delay_slot_splits.py <functions.csv> <elf> [--dry-run]
"""
import struct
import sys


def load_segments(elf):
    phoff = struct.unpack_from('<I', elf, 0x1C)[0]
    phnum = struct.unpack_from('<H', elf, 0x2C)[0]
    segs = []
    for i in range(phnum):
        p_type, off, vaddr, _paddr, filesz, _memsz = struct.unpack_from('<6I', elf, phoff + i * 32)
        if p_type == 1:
            segs.append((vaddr, off, filesz))
    return segs


def make_reader(elf):
    segs = load_segments(elf)

    def word(addr):
        for vaddr, off, filesz in segs:
            if vaddr <= addr < vaddr + filesz:
                return struct.unpack_from('<I', elf, off + addr - vaddr)[0]
        return None
    return word


def is_conditional_branch(w):
    """Conditional branches: their fall-through continues into the next fragment. Unconditional jumps
    (j/jal/jr/jalr) never fall through, and extending them would swallow the next function's entry."""
    op = w >> 26
    if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):
        return not (op in (4, 0x14) and ((w >> 21) & 0x1F) == 0 and ((w >> 16) & 0x1F) == 0)  # beq $0,$0 = b
    if op == 1 and ((w >> 16) & 0x1F) in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13):
        return True
    if op in (0x10, 0x11, 0x12) and ((w >> 21) & 0x1F) == 8:
        return True
    return False


def is_fragment(name):
    """Only run on into anonymous fragments; a named function's slot must keep its own body (and any
    runtime stub bound to it)."""
    return name.startswith('entry_') or name.startswith('FUN_')


def has_delay_slot(w):
    op = w >> 26
    if op in (2, 3):                                   # j, jal
        return True
    if op == 0 and (w & 0x3F) in (8, 9):              # jr, jalr
        return True
    if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):    # beq bne blez bgtz (+likely)
        return True
    if op == 1 and ((w >> 16) & 0x1F) in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13):
        return True                                    # bltz bgez (+likely, +al)
    if op in (0x10, 0x11, 0x12) and ((w >> 21) & 0x1F) == 8:
        return True                                    # bc0/bc1/bc2
    return False


def fix(csv_path, elf_path, dry_run=False):
    word = make_reader(open(elf_path, 'rb').read())
    lines = open(csv_path, encoding='utf-8').read().split('\n')
    rows = {}
    for idx, line in enumerate(lines):
        parts = line.split(',')
        if len(parts) < 3:
            continue
        try:
            start, end = int(parts[1], 16), int(parts[2], 16)
        except ValueError:
            continue
        rows[idx] = (parts, start, end)
    by_start = {}
    names = {}
    for idx, (parts, start, end) in rows.items():
        by_start.setdefault(start, end)
        names.setdefault(start, parts[0])

    changed = []
    for idx, (parts, start, end) in rows.items():
        new_end = end
        for _ in range(8):
            if new_end - start < 4:
                break
            last = word(new_end - 4)
            before = word(new_end - 8) if new_end - 8 >= start else None
            if last is None or not is_conditional_branch(last) or (before is not None and has_delay_slot(before)):
                break
            if new_end not in by_start or not is_fragment(names[new_end]):
                break
            # Run on through the following fragment so the delay slot and fall-through stay in one body.
            new_end = by_start[new_end]
        if new_end != end:
            parts[2] = '0x%08X' % new_end
            if len(parts) > 3:
                parts[3] = str(new_end - start)
            lines[idx] = ','.join(parts)
            changed.append((parts[0], start, end, new_end))
    for name, start, end, new_end in changed:
        print(f'  {name}: 0x{start:x}-0x{end:x} -> 0x{new_end:x}')
    if changed and not dry_run:
        open(csv_path, 'w', encoding='utf-8').write('\n'.join(lines))
    return changed


if __name__ == '__main__':
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    result = fix(sys.argv[1], sys.argv[2], '--dry-run' in sys.argv)
    print(f'{len(result)} function(s) extended over a split delay slot')
