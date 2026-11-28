#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 EVMF_SetInsVal(s32 value, u32 index);
/* code */
s32 EVMF_SetInsWord(s32 value, u32 index)
{
    return EVMF_SetInsVal(value, index);
}
