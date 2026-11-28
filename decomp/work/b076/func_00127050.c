#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Frees every in-use, unheld FIFO block from the one after `from` (0 = start) up to `to`. */
void func_00127050(FifoBlock *from, FifoBlock *to)
{
    FifoBlock *block;

    if (from == 0) {
        block = func_00126D18(0);
    } else {
        block = from->unk14;
    }
    while (block != to) {
        if (block == 0) {
            FIFO_ERROR(1272);
        }
        if (block->state == 2 && !FIFO_IS_HELD(block)) {
            func_00126C60(block);
            func_00126BD0(block, 1);
        }
        block = block->unk14;
    }
}
