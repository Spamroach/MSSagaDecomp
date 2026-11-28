"""Widen the main ELF's generated dense function table so it also covers dll_buf (0x516A00-0x726A00),
where the recompiled overlays are registered at runtime (recomp/src/mssaga_overlays.cpp).

PS2Recomp sizes the table from the main ELF's code range (0x100000-0x380FD4); the runtime refuses to
register anything outside it. Idempotent. Usage:
  py -P -E tools/extend_function_table.py recomp/generated/register_functions.cpp [end=0x726a00]
"""
import re
import sys


def main(path, end=0x726A00):
    s = open(path, encoding='utf-8').read()
    base = int(re.search(r'g_ps2RecompiledFunctionTableBase = (0x[0-9a-fA-F]+)u;', s).group(1), 16)
    old_end = int(re.search(r'g_ps2RecompiledFunctionTableEnd = (0x[0-9a-fA-F]+)u;', s).group(1), 16)
    old_slots = int(re.search(r'g_ps2RecompiledFunctionTableSlotCount = (\d+)u;', s).group(1))
    if old_end >= end:
        print(f'table already ends at 0x{old_end:x}; nothing to do')
        return
    slots = (end - base) >> 2
    s = s.replace(f'g_ps2RecompiledFunctionTableEnd = 0x{old_end:x}u;', f'g_ps2RecompiledFunctionTableEnd = 0x{end:x}u;')
    s = s.replace(f'g_ps2RecompiledFunctionTableSlotCount = {old_slots}u;', f'g_ps2RecompiledFunctionTableSlotCount = {slots}u;')
    s = s.replace(f'g_ps2RecompiledFunctionTable[{old_slots}u] = {{}};', f'g_ps2RecompiledFunctionTable[{slots}u] = {{}};')
    assert f'[{slots}u]' in s and f'0x{end:x}u' in s, 'table declarations not found'
    open(path, 'w', encoding='utf-8').write(s)
    print(f'function table 0x{base:x}-0x{old_end:x} ({old_slots} slots) -> 0x{base:x}-0x{end:x} ({slots} slots)')


if __name__ == '__main__':
    main(sys.argv[1], int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x726A00)
