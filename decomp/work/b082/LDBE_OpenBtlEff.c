#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_00286078;
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
/* code */
/* Releases the loaded battle-effect file's FIFO memory. */
s32 LDBE_OpenBtlEff(void)
{
    if (D_00286078 == 1) {
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
        D_00286078 = 0;
    }
    return 1;
}
