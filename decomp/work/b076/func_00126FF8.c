#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *addrPrev; struct FifoBlock *addrNext; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
typedef struct FifoList { FifoBlock *head; FifoBlock *tail; } FifoList;
#define FIFO_ERROR(line) PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", line)
#define FIFO_IS_HELD(b) ((*(u32 *)&(b)->unk1C & 0xFFFF0000) != 0)
extern u16 D_00457228;
/* code */
/* Returns whether FIFO block `block` lies inside the gap between `prev` (0 = start) and `next` (0 = end). */
s32 func_00126FF8(FifoBlock *block, FifoBlock *prev, FifoBlock *next)
{
    s32 start;
    s32 end;

    if (prev == 0) {
        start = 0;
    } else {
        start = prev->block + prev->size;
    }
    if (next == 0) {
        end = D_00457228;
    } else {
        end = next->block;
    }
    if (block->block < start) {
        return 0;
    }
    return block->block + block->size <= end;
}
