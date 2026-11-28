#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Joins two address-adjacent FIFO blocks `a` and `b` (one of them free); the non-free one survives and is returned. */
FifoBlock *func_00126F18(FifoBlock *a, FifoBlock *b)
{
    if ((a->state != 0 && b->state != 0) || a->state == b->state) {
        FIFO_ERROR(1200);
    }
    if (a->state == 0) {
        b->block = a->block;
        b->size += a->size;
        b->unk10 = a->unk10;
        if (a->unk10 != 0) {
            a->unk10->unk14 = b;
        } else {
            D_00457220 = b;
        }
        a->unk10 = 0;
        a->unk14 = 0;
        return b;
    }
    a->size += b->size;
    a->unk14 = b->unk14;
    if (b->unk14 != 0) {
        b->unk14->unk10 = a;
    }
    b->unk10 = 0;
    b->unk14 = 0;
    return a;
}
