#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Returns the size in bytes of the allocated block owned by `id` (0 when there is none). */
s32 FIFO_GetSize(s32 id)
{
    FifoBlock *block;

    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (block->id == id) {
            return block->size << 9;
        }
    }
    return 0;
}
