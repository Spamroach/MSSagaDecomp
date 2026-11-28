#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_00442DC8[];
/* code */
/* Returns whether bank slot `slot` has finished loading (state 4), or -1 for a bad slot. */
s32 SND_RegistEndChk(u32 slot)
{
    if (slot >= 2) {
        return -1;
    }
    return D_00442DC8[slot] == 4;
}
