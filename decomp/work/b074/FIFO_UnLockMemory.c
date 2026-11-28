#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; s32 unk10; s32 unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock D_00447808[2000];
extern void PS2_SysError2(const char *fmt, ...);
/* code */
/* Decrements the lock count of allocated FIFO block `handle` (not below 0) and returns it. */
s32 FIFO_UnLockMemory(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_UnLockMemory :handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_UnLockMemory :handle[%d] error2\n", handle);
        return -1;
    }
    block->lockCount--;
    if (block->lockCount < 0) {
        block->lockCount = 0;
    }
    return block->lockCount;
}
