#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; s32 unk8; s32 unkC; } DiscSoundSlot;
extern DiscSoundSlot D_003D7958[2];
extern void ADXT_SetOutVol(s32 adxt, s32 vol);
extern void ADXT_Stop(s32 adxt);
/* code */
/* Mutes and stops the playback of every stream slot. */
void DISC_SeAllStop(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        ADXT_SetOutVol(D_003D7958[i].unkC, -960);
        ADXT_Stop(D_003D7958[i].unkC);
    }
}
