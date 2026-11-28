#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Best fit: the smallest block of list 1 in range [prev, next] that holds at least `size` units. */
FifoBlock *func_001276D8(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;
    FifoBlock *best;

    best = NULL;
    for (block = D_00457208[1][0]; block != NULL; block = block->next) {
        if (func_00126FF8(block, prev, next) == 1 && block->size >= size) {
            if (best == NULL) {
                best = block;
            }
            if (block->size < best->size) {
                best = block;
            }
        }
    }
    return best;
}
