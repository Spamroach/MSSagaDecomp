#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unk1; s16 unk2; s16 fade; u8 pad6[2]; s32 unk8; s32 unkC; s32 unk10; u32 lastVsync; } Sub6A2358Work;
/* code */
/* Returns the number of frames that passed since work->lastVsync. */
s32 func_0057A6F0(Sub6A2358Work *work)
{
    if ((u32)SYS_GetVsyncCnt() >= work->lastVsync) {
        return (SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
}
