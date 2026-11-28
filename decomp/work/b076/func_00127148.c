#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Returns the smallest closed, unlocked in-use FIFO block after `from` (0 = start) up to `to`. */
FifoBlock *func_00127148(FifoBlock *from, FifoBlock *to)
{
    FifoBlock *block;
    FifoBlock *best;

    if (from == 0) {
        block = func_00126D18(0);
    } else {
        block = from->unk14;
    }
    best = 0;
    for (; block != to; block = block->unk14) {
        if (block->state == 2 && block->lockCount == 0 && block->closeCount != 0) {
            if (best == 0 || best->size > block->size) {
                best = block;
            }
        }
    }
    return best;
}
