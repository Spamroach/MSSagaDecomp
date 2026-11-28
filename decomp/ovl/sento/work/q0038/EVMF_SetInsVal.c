#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005EC0B0[8];
/* code */
/* Stores value into message insert slot index (0-7); returns 1, or 0 when index is out of range. */
s32 EVMF_SetInsVal(s32 value, u32 index)
{
    if (index >= 8) return 0;
    D_005EC0B0[index] = value;
    return 1;
}
