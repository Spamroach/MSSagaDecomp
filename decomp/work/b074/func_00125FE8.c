#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void *FIFO_GetAddress(s32 handle);
/* code */
/* Returns the FIFO memory address holding disc file `fileId`, or 0 when it is not loaded. */
void *func_00125FE8(u16 fileId)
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
    return FIFO_GetAddress(handle);
}
