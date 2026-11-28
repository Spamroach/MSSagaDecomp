#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Appends a FIFO block to the tail of block list `list` and marks it with that list's state. */
void func_00126BD0(FifoBlock *block, u8 list)
{
    if (block == 0) {
        FIFO_ERROR(1040);
    }
    if (D_00457208[list][0] == 0) {
        D_00457208[list][0] = block;
    }
    block->prev = D_00457208[list][1];
    block->next = 0;
    if (D_00457208[list][1] != 0) {
        D_00457208[list][1]->next = block;
    }
    D_00457208[list][1] = block;
    block->state = list;
}
