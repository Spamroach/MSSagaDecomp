#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 pad1[3]; s16 fade; u8 pad6[2]; s32 unk8; u8 padC[8]; u32 lastVsync; } Sub6A2358Work;
/* code */
/* Returns the number of frames that passed since work->lastVsync. */
s32 func_006A35D8(Sub6A2358Work *work)
{
    if ((u32)SYS_GetVsyncCnt() >= work->lastVsync) {
        return (SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
}
