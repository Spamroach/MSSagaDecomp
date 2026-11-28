#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; s32 unk8; s32 unkC; } DiscSoundSlot;
extern DiscSoundSlot D_003D7958[2];
extern s32 ADXT_GetStat(s32 adxt);
/* code */
/* Returns the play state of a stream slot (-1 = unused), asking ADX for the state while it plays. */
s32 DISC_GetStreamStat(s32 slot)
{
    s32 state;
    s32 adxStat;

    if (D_003D7958[slot].unkC == 0) {
        return -1;
    }
    if (D_003D7958[slot].unk0 == 0xFFFF) {
        return -1;
    }
    state = D_003D7958[slot].unk4;
    if (state == 1) {
        return 3;
    }
    if (state == 4) {
        adxStat = ADXT_GetStat(D_003D7958[slot].unkC);
        if (adxStat == 3) {
            return 4;
        }
        if (adxStat == 6) {
            return 8;
        }
        return 2;
    }
    return state;
}
