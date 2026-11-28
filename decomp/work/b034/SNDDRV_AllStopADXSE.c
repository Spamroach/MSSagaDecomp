#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRV_GetStat(u16 id);
/* code */
/* Stops every ADX sound effect slot that is still playing. */
void SNDDRV_AllStopADXSE(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk0 != 0xFFFF) {
            s32 stat = SNDDRV_GetStat(D_00442D48[i].unk0);
            if (stat != 0 && stat != 4) {
                SNDDRV_StopSound(D_00442D48[i].unk0);
            }
        }
    }
}
