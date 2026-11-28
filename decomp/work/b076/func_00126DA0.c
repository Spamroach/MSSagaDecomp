#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Merges every run of adjacent free FIFO blocks into one, returning the spare nodes to the unused list. */
void func_00126DA0(void)
{
    FifoBlock *block = D_00457220;
    FifoBlock *next;

    if (block->block != 0) {
        FIFO_ERROR(1123);
    }
    while (block->unk14 != 0) {
        if (block->state == 1) {
            next = block->unk14;
            if (next->state == block->state) {
                block->size += next->size;
                block->unk14 = next->unk14;
                if (block->unk14 == block) {
                    FIFO_ERROR(1133);
                }
                if (block->unk14 != 0) {
                    block->unk14->unk10 = block;
                }
                func_00126C60(next);
                func_00126BD0(next, 0);
            } else {
                block = next;
            }
        } else {
            block = block->unk14;
        }
    }
}
