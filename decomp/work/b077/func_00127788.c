#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Returns the head block of list 2 if it is in range [prev, next], holds `size` units and is neither closed nor locked. */
FifoBlock *func_00127788(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;

    block = D_00457208[2][0];
    if (block == NULL || func_00126FF8(block, prev, next) != 1) {
    fail:
        return NULL;
    }
    if (block->size < size || block->closeCount > 0 || block->lockCount > 0) {
        goto fail;
    }
    return block;
}
