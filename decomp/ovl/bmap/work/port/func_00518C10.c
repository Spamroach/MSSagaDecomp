#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u16 func_00518AE8(u32 desc);
extern s32 func_00518BD8(u8 *data, s32 bitPos);
/* code */
/* Reads a field of func_00517640(code) bits (MSB first) from a bit stream starting at bitPos. */
u32 func_00518C10(u8 *data, s32 bitPos, u32 code)
{
    s32 i;
    u32 value = 0;

    for (i = 0; i < func_00518AE8(code); i++) {
        s32 bit = func_00518BD8(data, bitPos + i);
        s32 top = func_00518AE8(code) - 1;

        value |= bit << (top - i);
    }
    return value;
}
