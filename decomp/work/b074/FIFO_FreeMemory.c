#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; s32 unk10; s32 unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock D_00447808[2000];
extern void PS2_SysError2(const char *fmt, ...);
extern void func_00126C60(FifoBlock *block);
extern void func_00126BD0(FifoBlock *block, u8 list);
/* code */
/* Frees allocated FIFO block `handle` (moves it back to the free list) unless it is closed or locked. */
s32 FIFO_FreeMemory(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error1\n", handle);
        return -1;
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error2\n", handle);
        return -1;
    }
    if (block->closeCount != 0) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error3\n", handle);
        return -3;
    }
    if (block->lockCount != 0) {
        PS2_SysError2("FIFO_FreeMemory :handle[%d] error4\n", handle);
        return -2;
    }
    func_00126C60(block);
    func_00126BD0(block, 1);
    return 1;
}
