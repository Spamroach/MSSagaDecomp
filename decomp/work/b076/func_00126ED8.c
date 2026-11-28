#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Returns the first in-use FIFO block that is neither locked nor closed (0 if none). */
FifoBlock *func_00126ED8(void)
{
    FifoBlock *block;

    for (block = D_00457208[2][0]; block != 0; block = block->next) {
        if (!FIFO_IS_HELD(block)) {
            return block;
        }
    }
    return 0;
}
