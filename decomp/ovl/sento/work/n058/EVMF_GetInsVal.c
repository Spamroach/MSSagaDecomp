#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005EC0B0[8];
/* code */
/* Returns message insert slot idx (0-7), or -1 if idx is out of range. */
s32 EVMF_GetInsVal(u32 idx)
{
    if (idx >= 8) {
        return -1;
    }
    return D_005EC0B0[idx];
}
