#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; s32 unk8; struct FifoBlock *next; s32 unk10; s32 unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock *D_00457220;
/* code */
/* Returns the bytes held by blocks that are neither open nor locked (i.e. could be freed). */
s32 FIFO_KaihoKanoSize(void)
{
    FifoBlock *block;
    s32 total = 0;

    for (block = D_00457220; block != 0; block = (FifoBlock *)block->unk14) {
        if ((*(u32 *)&block->unk1C & 0xFFFF0000) == 0) {
            total += block->size;
        }
    }
    return total << 9;
}
