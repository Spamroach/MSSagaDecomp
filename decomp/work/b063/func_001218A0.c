#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Writes a 128-bit GS register packet entry: 64-bit data plus register address. */
void func_001218A0(u32 *dst, u32 reg, unsigned long data)
{
    dst[0] = data & 0xFFFFFFFF;
    dst[1] = data >> 32;
    dst[2] = reg;
    dst[3] = 0;
}
