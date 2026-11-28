#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Packs six bit fields into one 64-bit DMA tag word (long is 64 bits with this compiler). */
void func_00121800(unsigned long *dst, unsigned long irq, u32 addr, u32 id, u32 pce, u32 mode, u32 qwc)
{
    *dst = (irq << 63) | ((unsigned long)(addr & 0xFFFFFFF0) << 32) | ((unsigned long)id << 31) | ((unsigned long)pce << 28) |
           ((unsigned long)mode << 26) | (unsigned long)qwc;
}
