#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Builds a 128-bit tag (four words) from a 64-bit value and six bit fields. */
void func_00121850(u32 *dst, unsigned long data, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    dst[0] = (e << 15) | f;
    dst[1] = (d << 14) | (c << 15) | (b << 26) | (a << 28);
    dst[2] = data & 0xFFFFFFFF;
    dst[3] = data >> 32;
}
