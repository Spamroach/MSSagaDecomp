#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbLoadWork { u8 step; u8 request; s8 readId; } LdbLoadWork;
extern Task *D_00286074;
extern u8 D_00286078;
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
/* code */
/* Cancels the battle-effect load, freeing the loaded file if present. */
s32 LDBE_LoadCancel(void)
{
    LdbLoadWork *work;

    if (D_00286074 == 0) {
        if (D_00286078 == 1) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            D_00286078 = 0;
        }
    } else {
        work = (LdbLoadWork *)D_00286074->state;
        if (D_00286078 == 1) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            D_00286078 = 0;
            work->request = 3;
        } else {
            work->request = 2;
        }
    }
    return 1;
}
