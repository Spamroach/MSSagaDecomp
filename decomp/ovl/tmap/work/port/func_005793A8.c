#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern u16 func_00579280(u32 desc);
extern s32 func_00579370(u8 *data, s32 bitPos);
/* code */
/* Reads a field of func_00517640(code) bits (MSB first) from a bit stream starting at bitPos. */
u32 func_005793A8(u8 *data, s32 bitPos, u32 code)
{
    s32 i;
    u32 value = 0;

    for (i = 0; i < func_00579280(code); i++) {
        s32 bit = func_00579370(data, bitPos + i);
        s32 top = func_00579280(code) - 1;

        value |= bit << (top - i);
    }
    return value;
}
