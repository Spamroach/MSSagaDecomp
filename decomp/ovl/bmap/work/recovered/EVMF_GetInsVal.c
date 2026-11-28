#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00649248[8];
/* code */
s32 EVMF_GetInsVal(u32 idx)
{
    if (idx >= 8) {
        return -1;
    }
    return D_00649248[idx];
}
