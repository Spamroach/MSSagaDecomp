#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_GetHandle(s32 fifoId);
extern s32 FIFO_OpenMemory(s32 handle);
extern s32 FIFO_FreeMemory(s32 handle);
/* code */
/* Opens and frees the FIFO memory of disc file `fileId`; returns 1 when it was freed. */
s32 func_00126038(u16 fileId)
{
    s32 fifoId;
    s32 handle;

    fifoId = DISC_GetFifoId(fileId);
    if (fifoId < 0) {
        return 0;
    }
    handle = FIFO_GetHandle(fifoId);
    if (handle == -1) {
        return 0;
    }
    if (FIFO_OpenMemory(handle) != 0) {
        return 0;
    }
    return FIFO_FreeMemory(handle) == 1;
}
