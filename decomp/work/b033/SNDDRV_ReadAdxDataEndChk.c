#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns 1 when every ADX preload slot is either free (0) or finished loading (3). */
s32 SNDDRV_ReadAdxDataEndChk(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk4 != 0 && D_00442D48[i].unk4 != 3) {
            return 0;
        }
    }
    return 1;
}
