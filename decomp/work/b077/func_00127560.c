#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Numbers the blocks of FIFO list 2 in order, walking from its tail back to its head. */
void func_00127560(void)
{
    FifoBlock *block;
    s16 order;

    block = D_00457208[2][1];
    order = 0;
    while (block != NULL) {
        block->unk1C = order++;
        block = block->prev;
    }
}
