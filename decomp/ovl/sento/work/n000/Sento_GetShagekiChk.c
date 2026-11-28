#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 if the character no has a shooting-type sort key (2..6), else 0. */
s32 Sento_GetShagekiChk(u16 no)
{
    s32 kinds[6] = { 2, 3, 4, 5, 6, -1 };
    s32 i;
    u8 key = GLB_DATA->unk12024[no].unk19;

    for (i = 0; kinds[i] >= 0; i++) {
        if (key == kinds[i]) {
            return 1;
        }
    }
    return 0;
}
