#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_00626BB0[8];
extern s16 D_00626BC0[8];
/* code */
/* Returns 1 when no cancelled disc read is still pending in either cancel list. */
s32 FMAP_DISC_ReadCancelIsEnd(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00626BB0[i] != -1 || D_00626BC0[i] != D_00626BB0[i]) {
            return 0;
        }
    }
    return 1;
}
