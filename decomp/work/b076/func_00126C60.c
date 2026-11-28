#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Unlinks a FIFO block from the block list of its current state. */
void func_00126C60(FifoBlock *block)
{
    if (block == 0) {
        FIFO_ERROR(1067);
        return;
    }
    if (D_00457208[block->state][0] == block) {
        D_00457208[block->state][0] = block->next;
    }
    if (D_00457208[block->state][1] == block) {
        D_00457208[block->state][1] = block->prev;
    }
    if (block->prev != 0) {
        block->prev->next = block->next;
    }
    if (block->next != 0) {
        block->next->prev = block->prev;
    }
    block->next = 0;
    block->prev = 0;
}
