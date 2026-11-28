#include "common.h"
#include "game_decls.h"
/* decls */
extern void SNDDRV_DelAdxData(u16 id);
/* code */
/* Releases every occupied ADX preload slot. */
void SNDDRV_DelAdxData_All(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00442D48[i].unk0 != 0xFFFF) {
            SNDDRV_DelAdxData(D_00442D48[i].unk0);
        }
    }
}
