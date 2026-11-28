#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Clears every FIFO block and list, then makes one free block spanning the whole pool. */
void FIFO_Reset(void)
{
    FifoBlock *block;
    s32 i;
    s32 j;

    block = D_00447808;
    for (i = 0; i < 3; i++) {
        for (j = 1; j >= 0; j--) {
            D_00457208[i][j] = 0;
        }
    }
    for (i = 0; i < 2000; i++) {
        block->handle = i;
        block->state = 0;
        block->prev = 0;
        block->next = 0;
        block->unk10 = 0;
        block->unk14 = 0;
        block->block = 0xFFFF;
        block->size = 0;
        block->unk1C = 0;
        block->closeCount = 0;
        block->lockCount = 0;
        func_00126BD0(block++, 0);
    }
    block = D_00457208[0][0];
    func_00126C60(block);
    block->unk14 = 0;
    block->unk10 = 0;
    block->block = 0;
    block->state = 1;
    block->size = D_00457228;
    func_00126BD0(block, 1);
    D_00457220 = block;
}
