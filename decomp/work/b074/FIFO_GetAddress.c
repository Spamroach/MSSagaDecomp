#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; s32 unk10; s32 unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock D_00447808[2000];
extern u8 *D_00457224;
extern void PS2_SysError2(const char *fmt, ...);
/* code */
/* Returns the memory address of allocated FIFO block `handle` (0 when it is not allocated). */
void *FIFO_GetAddress(s32 handle)
{
    FifoBlock *block;

    if ((u32)handle >= 2000) {
        PS2_SysError2("FIFO_GetAddress : handle[%d] outrange\n", handle);
    }
    block = &D_00447808[handle];
    if (block->state != 2) {
        PS2_SysError2("FIFO_GetAddress :handle[%d] invalid \n\x81\x42", handle);
        return 0;
    }
    return D_00457224 + (block->block << 9);
}
