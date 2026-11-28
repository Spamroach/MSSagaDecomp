#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; s32 unk8; struct FifoBlock *next; s32 unk10; s32 unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock D_00447808[2000];
extern void PS2_SysError2(const char *fmt, ...);
/* code */
/* Releases one open reference of FIFO block `handle`; returns the remaining open count (-1 on error). */
s32 FIFO_OpenMemory(u32 handle)
{
    FifoBlock *block;

    if (handle >= 2000) {
        PS2_SysError2("FIFO_OpenMemory :handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_OpenMemory :handle[%d] error2\n", handle);
        return -1;
    }
    if (--block->closeCount < 0) {
        block->closeCount = 0;
    }
    return block->closeCount;
}
