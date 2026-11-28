#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* First fit: the first block of list 2 in range [prev, next] that holds `size` units and is neither closed nor locked. */
FifoBlock *func_001279A0(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;

    block = D_00457208[2][0];
    while (block != NULL) {
        if (func_00126FF8(block, prev, next) == 1 && block->size >= size && block->closeCount <= 0 && block->lockCount <= 0) {
            return block;
        }
        block = block->next;
    }
    return block; /* NULL: the list ran out */
}
