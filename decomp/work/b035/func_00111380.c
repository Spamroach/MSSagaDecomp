#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndDrvSlot { u16 unk0; u16 unk2; u16 unk4; } SndDrvSlot;
extern SndDrvSlot D_00442D48[5];
extern u16 sndFileTbl[];
extern s32 SNDDRV_GetStat(u16 id);
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_CheckID(s32 fifoId, s32 mode);
extern s32 FIFO_GetHandle(s32 fifoId);
extern s32 FIFO_CheckIDLock(s32 id);
extern s32 FIFO_CheckIDClose(s32 id);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
/* code */
/* Releases the FIFO memory of sound slots being freed (state 4) once their sound has stopped, then resets them. */
void func_00111380(void)
{
    s32 i;
    s32 stat;
    s32 fifoId;
    s32 handle;
    u16 state;
    SndDrvSlot *slot = D_00442D48;

    for (i = 0; i < 5; i++, slot++) {
        state = slot->unk4;
        if (state == 4) {
            stat = SNDDRV_GetStat(slot->unk0);
            if (stat == 0 || stat == state) {
                fifoId = DISC_GetFifoId(sndFileTbl[slot->unk0]);
                if (FIFO_CheckID(fifoId, 0) == 1) {
                    handle = FIFO_GetHandle(fifoId);
                    if (FIFO_CheckIDLock(fifoId) > 0) {
                        FIFO_UnLockMemory(handle);
                    }
                    if (FIFO_CheckIDClose(fifoId) > 0) {
                        FIFO_OpenMemory(handle);
                    }
                    slot->unk0 = 0xFFFF;
                } else {
                    slot->unk0 = 0xFFFF;
                }
                slot->unk2 = 0xFFFF;
                slot->unk4 = 0;
            }
        }
    }
}
