#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *addrPrev; struct FifoBlock *addrNext; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
typedef struct FifoList { FifoBlock *head; FifoBlock *tail; } FifoList;
#define FIFO_ERROR(line) PS2_SysError2("%s %d\n", "d:/projects/GRPG/SYS/FIFO/lib_FIFO.c", line)
#define FIFO_IS_HELD(b) ((*(u32 *)&(b)->unk1C & 0xFFFF0000) != 0)
extern void PS2_SysError2(const char *fmt, ...);
extern FifoBlock D_00447808[2000];
/* code */
/* Returns the in-use FIFO block whose range of memory blocks contains `pos` (0 with an error if none). */
FifoBlock *func_00126D18(s32 pos)
{
    FifoBlock *block = D_00447808;
    s32 i;

    for (i = 0; i < 2000; i++, block++) {
        if (block->state != 0 && pos >= block->block && pos <= block->block + block->size - 1) {
            return block;
        }
    }
    FIFO_ERROR(1108);
    return 0;
}
