#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; s32 unk8; s32 unkC; } DiscSoundSlot;
extern DiscSoundSlot D_003D7958[2];
/* code */
/* Starts sound "soundId" on the first created but unused stream slot; returns the slot or -1. */
s32 DISC_StreamStartSE(s32 soundId)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC != 0 && D_003D7958[i].unk0 == 0xFFFF) {
            D_003D7958[i].unk0 = soundId;
            D_003D7958[i].unk4 = 3;
            return i;
        }
    }
    return -1;
}
