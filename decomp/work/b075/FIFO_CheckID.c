#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Returns 1 when an allocated FIFO block owned by `id` exists (moving it to the end of the list when `touch` is 1), else -1. */
s32 FIFO_CheckID(s32 id, s32 touch)
{
    FifoBlock *block;

    if (id == -1) {
        return -1;
    }
    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == id) {
            break;
        }
    }
    if (block == 0) {
        return -1;
    }
    if (touch == 1) {
        func_00126C60(block);
        func_00126BD0(block, 2);
    }
    return 1;
}
