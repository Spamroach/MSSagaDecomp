#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Takes the first block of list 2 that, merged with its free neighbours in memory, holds `size` units. */
FifoBlock *func_00127A50(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;
    FifoBlock *neighbour[2];
    s32 total;
    s32 i;
    s32 result;

    for (block = D_00457208[2][0]; block != NULL; block = block->next) {
        if (func_00126FF8(block, prev, next) != 1 || block->closeCount > 0 || block->lockCount > 0) {
            continue;
        }
        neighbour[0] = block->unk10;
        neighbour[1] = block->unk14;
        total = block->size;
        for (i = 0; i < 2; i++) {
            if (neighbour[i] != NULL) {
                result = func_00126FF8(neighbour[i], prev, next);
                if (result != 1) {
                    neighbour[i] = NULL;
                } else if (neighbour[i]->state != result) {
                    neighbour[i] = NULL;
                } else {
                    total += neighbour[i]->size;
                }
            }
        }
        if (neighbour[0] == NULL && neighbour[1] == NULL) {
            continue;
        }
        if (total < size) {
            continue;
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        if (neighbour[0] != NULL) {
            func_00126C60(neighbour[0]);
            func_00126BD0(neighbour[0], 0);
            func_00126F18(neighbour[0], block);
        }
        if (neighbour[1] != NULL) {
            func_00126C60(neighbour[1]);
            func_00126BD0(neighbour[1], 0);
            func_00126F18(block, neighbour[1]);
        }
        return block;
    }
    return NULL;
}
