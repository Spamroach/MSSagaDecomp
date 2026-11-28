#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Counts the FIFO blocks in block list `list`. */
s32 func_00126E98(u8 list)
{
    FifoBlock *block;
    s32 count = 0;

    for (block = D_00457208[list][0]; block != 0; block = block->next) {
        count++;
    }
    return count;
}
