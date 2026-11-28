#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
/* code */
/* Compacts FIFO memory after `cur` up to `end`: slides blocks together and merges the free ones; returns the last block visited. */
FifoBlock *func_00127398(FifoBlock *end, FifoBlock *cur)
{
    FifoBlock *next;
    FifoBlock *prev;

    func_00127050(end, cur);
    func_00126DA0();
    if (cur == NULL) {
        cur = func_00126D18(D_00457228 - 1);
    } else {
        cur = cur->unk10;
    }
    if (cur == end) {
        return NULL;
    }
    if (cur == NULL) {
        return NULL;
    }
    while (cur->unk10 != end) {
        next = cur->unk10;
        if (next == NULL || next == end || cur == NULL || cur == end) {
            return cur;
        }
        if (*(u32 *)&cur->unk1C & 0xFFFF0000) {
            cur = next;
        } else {
            if (next->lockCount != 0) {
                PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x5BF);
            }
            if (next->state == 0) {
                PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", 0x5C2);
            }
            if (next->closeCount != 0) {
                memmove(D_00457224 + ((next->block + cur->size) << 9), D_00457224 + (next->block << 9), next->size << 9);
                cur->block = next->block;
                next->block = cur->block + cur->size;
                prev = cur->unk14;
                cur->unk10 = next->unk10;
                cur->unk14 = next;
                next->unk14 = prev;
                next->unk10 = cur;
                if (cur->unk10 != NULL) {
                    cur->unk10->unk14 = cur;
                } else {
                    D_00457220 = cur;
                }
                if (next->unk14 != NULL) {
                    next->unk14->unk10 = next;
                }
            } else {
                func_00126C60(cur);
                func_00126BD0(cur, 0);
                func_00126F18(next, cur);
                cur = next;
            }
        }
    }
    return cur;
}
