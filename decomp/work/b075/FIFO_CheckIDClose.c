#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Returns the open count of the allocated block owned by `id` (-1 when there is none). */
s32 FIFO_CheckIDClose(s32 id)
{
    FifoBlock *block;

    if (id < 0) {
        PS2_SysError2("FIFO_CheckIDClose : id[%d] error", id);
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
    return block->closeCount;
}
