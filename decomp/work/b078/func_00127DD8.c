#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock *func_001276D8(s32 size, FifoBlock *prev, FifoBlock *next);
/* code */
/* Finds a gap between held blocks in [prev, next] big enough for `size`, frees the unheld blocks of list 2 inside it and retries the best-fit allocation. */
FifoBlock *func_00127DD8(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *gap[2];
    FifoBlock *block;

    gap[0] = prev;
    if (prev == NULL) {
        gap[1] = func_00126D18(0);
    } else {
        gap[1] = prev->unk14;
    }
    for (;;) {
        while (gap[1] != next && !(gap[1]->state == 2 && (gap[1]->closeCount > 0 || gap[1]->lockCount > 0))) {
            gap[1] = gap[1]->unk14;
        }
        if (func_00127118(gap[0], gap[1]) >= size) {
            break;
        }
        if (gap[1] == next) {
            return NULL;
        }
        if (gap[1]->unk14 == next) {
            return NULL;
        }
        gap[0] = gap[1];
        gap[1] = gap[1]->unk14;
    }
    for (;;) {
        block = D_00457208[2][0];
        while (block != NULL && (func_00126FF8(block, gap[0], gap[1]) != 1 || FIFO_IS_HELD(block))) {
            block = block->next;
        }
        if (block == NULL) {
            break;
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        func_00126DA0();
        block = func_001276D8(size, prev, next);
        if (block != NULL) {
            return block;
        }
    }
    return NULL;
}
