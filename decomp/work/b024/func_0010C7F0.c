#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 FIFO_CheckID(s32 id, s32 mode);
/* code */
/* Returns whether the sound data with the given number is resident in the FIFO. */
s32 func_0010C7F0(u16 soundNo)
{
    return FIFO_CheckID(soundNo + 0x6590, 0) == 1;
}
