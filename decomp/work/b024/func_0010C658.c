#include "common.h"
#include "game_decls.h"
/* decls */
extern void ADXT_Destroy(s32 adxt);
extern s32 ADXT_GetStat(s32 adxt);
extern void ADXT_SetOutVol(s32 adxt, s32 vol);
/* code */
/* Advances the state of both stream channels: stops finished/faded ones and frees stopped ones. */
void func_0010C658(void)
{
    s32 i;
    s32 stat;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC != 0) {
            if (D_003D7958[i].unk4 == 7) {
                if (D_003D7958[i].unk2 == 1) {
                    FIFO_UnLockMemory(FIFO_GetHandle(D_003D7958[i].unk0 + 0x6590));
                }
                ADXT_Destroy(D_003D7958[i].unkC);
                D_003D7958[i].unk0 = 0xFFFF;
                D_003D7958[i].unk4 = 0;
                D_003D7958[i].unkC = 0;
            } else if (D_003D7958[i].unk4 == 4) {
                stat = ADXT_GetStat(D_003D7958[i].unkC);
                if (stat == 5 || stat == 0) {
                    D_003D7958[i].unk4 = 7;
                    ADXT_SetOutVol(D_003D7958[i].unkC, -960);
                } else if (stat == 6) {
                    D_003D7958[i].unk4 = 3;
                }
            } else if (D_003D7958[i].unk4 == 6) {
                ADXT_SetOutVol(D_003D7958[i].unkC, -960);
                D_003D7958[i].unk4 = 7;
            }
        }
    }
}
