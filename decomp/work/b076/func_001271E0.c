#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Splits FIFO block `block` after `size` memory blocks; the rest goes into a free node taken from the unused list. */
void func_001271E0(FifoBlock *block, s32 size)
{
    FifoBlock *rest;
    FifoBlock *next;

    if (block->size != size) {
        if (block->size < size) {
            FIFO_ERROR(1353);
        }
        rest = D_00457208[0][0];
        if (rest == 0) {
            FIFO_ERROR(1358);
        }
        func_00126C60(rest);
        func_00126BD0(rest, 1);
        rest->block = block->block + size;
        rest->size = block->size - size;
        rest->unk10 = block;
        next = block->unk14;
        rest->unk14 = next;
        if (next != 0) {
            next->unk10 = rest;
        }
        block->size = size;
        block->unk14 = rest;
    }
}
