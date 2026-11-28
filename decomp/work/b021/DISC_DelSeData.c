#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; u8 pad8[4]; s32 unkC; } DiscSoundSlot;
extern DiscSoundSlot D_003D7958[2];
extern s32 FIFO_CheckID(s32 id, s32 arg1);
extern s32 FIFO_GetHandle(s32 id);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
extern void ADXT_Destroy(s32 adxt);
/* code */
/* Destroys the stream slot playing sound data "dataId" and releases its FIFO memory. */
void DISC_DelSeData(u16 dataId)
{
    DiscSoundSlot *slot;
    s32 i;
    s32 fifoId;
    s32 handle;

    slot = D_003D7958;
    for (i = 0; i < 2; i++, slot++) {
        if (slot->unk0 == dataId) {
            fifoId = slot->unk0 + 0x6590;
            if (FIFO_CheckID(fifoId, 0) == 1) {
                ADXT_Destroy(slot->unkC);
                slot->unk0 = 0xFFFF;
                slot->unkC = 0;
                handle = FIFO_GetHandle(fifoId);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
                return;
            }
        }
    }
}
