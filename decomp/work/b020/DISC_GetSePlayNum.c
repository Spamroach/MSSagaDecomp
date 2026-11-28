#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; s32 unk8; s32 unkC; } DiscSoundSlot;
extern DiscSoundSlot D_003D7958[2];
extern s32 ADXT_GetStat(s32 adxt);
/* code */
/* Counts the stream slots with mode 0 whose ADX playback is active (not stopped or finished). */
s32 DISC_GetSePlayNum(void)
{
    s32 i;
    s32 count;
    s32 stat;

    count = 0;
    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC != 0 && D_003D7958[i].unk2 == 0) {
            stat = ADXT_GetStat(D_003D7958[i].unkC);
            if (stat != 0 && stat != 5) {
                count++;
            }
        }
    }
    return count;
}
