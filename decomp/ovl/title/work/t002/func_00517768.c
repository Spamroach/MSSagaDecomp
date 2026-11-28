#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 func_00517730(u8 *data, s32 bitPos);
extern s32 func_00517640(u32 code);
/* code */
/* Reads a field of func_00517640(code) bits (MSB first) from a bit stream starting at bitPos. */
u32 func_00517768(u8 *data, s32 bitPos, u32 code)
{
    s32 i;
    u32 value = 0;

    for (i = 0; i < func_00517640(code); i++) {
        s32 bit = func_00517730(data, bitPos + i);
        s32 top = func_00517640(code) - 1;

        value |= bit << (top - i);
    }
    return value;
}
