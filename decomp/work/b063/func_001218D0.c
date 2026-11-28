#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_001218A0(u32 *dst, u32 reg, unsigned long data);
/* code */
/* Writes a GS register 0x50 (BITBLTBUF) packet entry from its six fields. */
void func_001218D0(u32 *dst, u32 sbp, u32 sbw, u32 spsm, u32 dbp, unsigned long dbw, unsigned long dpsm)
{
    func_001218A0(dst, 0x50, (unsigned long)sbp | ((unsigned long)sbw << 16) | ((unsigned long)spsm << 24) |
                                 ((unsigned long)dbp << 32) | (dbw << 48) | (dpsm << 56));
}
