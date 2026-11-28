#include "common.h"
#include "game_decls.h"
/* decls */
/* The five ADX preload slots (id, read id, state) seen as plain words: this code indexes them flat. */
typedef struct SndDrvSlotWords { u16 word[15]; } SndDrvSlotWords;
extern u16 sndFileTbl[];
extern s32 SNDDRV_GetStat(u16 id);
extern s32 DISC_GetFifoId(u16 fileId);
/* code */
/* Frees the ADX preload slot of sound id (stops it first if it is still playing). */
void SNDDRV_DelAdxData(u16 id)
{
    s32 i;
    s32 stat;
    s32 fifoId;
    s32 handle;

    for (i = 0; i < 5; i++) {
        if (((SndDrvSlotWords *)D_00442D48)->word[i * 3] == id) {
            stat = SNDDRV_GetStat(id);
            if (stat != 0 && stat != 4) {
                SNDDRV_StopSound(id);
                ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] = 4;
                return;
            }
            fifoId = DISC_GetFifoId(sndFileTbl[id]);
            if (FIFO_CheckID(fifoId, 0) == 1) {
                handle = FIFO_GetHandle(fifoId);
                if (FIFO_CheckIDLock(fifoId) > 0) {
                    FIFO_UnLockMemory(handle);
                }
                if (FIFO_CheckIDClose(fifoId) > 0) {
                    FIFO_OpenMemory(handle);
                }
            }
            ((SndDrvSlotWords *)D_00442D48)->word[i * 3] = 0xFFFF;
            ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 1] = 0xFFFF;
            ((SndDrvSlotWords *)D_00442D48)->word[i * 3 + 2] = 0;
            return;
        }
    }
}
