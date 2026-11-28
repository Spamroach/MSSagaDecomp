#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; s32 unk8; s32 unkC; } DiscSoundSlot;
extern DiscSoundSlot D_003D7958[2];
extern s32 FIFO_CheckID(s32 fifoId, s32 mode);
/* code */
/* Returns 1 while the stream slot holding sound "soundId" is still waiting for its data, else 0. */
s32 DISC_SeReadMachi(u16 soundId)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unk0 == soundId) {
            if (FIFO_CheckID(D_003D7958[i].unk0 + 0x6590, 0) == 1 && D_003D7958[i].unk2 != 0 && D_003D7958[i].unk4 == 2) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
