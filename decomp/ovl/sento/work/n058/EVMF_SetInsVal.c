#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005EC0B0[8];
extern s32 EVMF_SetInsVal();
/* code */
/* Stores value into message insert slot idx (0-7); 1 on success, 0 if idx is out of range.
 * Old-style definition: the merged EVMF_SetInsWord port still calls it as EVMF_SetInsVal(). */
s32 EVMF_SetInsVal(value, idx)
    s32 value;
    u32 idx;
{
    if (idx >= 8) {
        return 0;
    }
    D_005EC0B0[idx] = value;
    return 1;
}
