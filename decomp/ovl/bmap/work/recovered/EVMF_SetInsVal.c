#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00649248[8];
/* code */
s32 EVMF_SetInsVal(s32 value, u32 index)
{
    if (index >= 8) return 0;
    D_00649248[index] = value;
    return 1;
}
