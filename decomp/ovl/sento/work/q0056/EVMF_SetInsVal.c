/* Matches on its own. Cannot merge: the merged EVMF_SetInsWord (ported, sento.c) calls EVMF_SetInsVal() with no
 * arguments and sento_decls.h declares it "void EVMF_SetInsVal(void)"; the real prototype is below. */
#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005EC0B0[8];
/* code */
/* Stores a value into one of the 8 message insert-value slots; returns 0 for a bad index. */
s32 EVMF_SetInsVal(s32 value, u32 index)
{
    if (index >= 8) return 0;
    D_005EC0B0[index] = value;
    return 1;
}
