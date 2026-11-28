#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRV_GetStat(u16 id);
/* code */
/* Returns 1 once every ADX sound effect slot is idle or stopped, else 0. */
s32 SNDDRV_EndChkAllStopADXSE(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk0 != 0xFFFF) {
            s32 stat = SNDDRV_GetStat(D_00442D48[i].unk0);
            if (stat != 0 && stat != 4) {
                return 0;
            }
        }
    }
    return 1;
}
