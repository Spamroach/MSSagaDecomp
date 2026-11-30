#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewWork { u8 state; u8 pad1[3]; s32 unk4; s16 unk8; s16 unkA; s32 unkC; s32 unk10; s32 unk14; u32 lastVsync; } SntanalysewWork;
/* code */
/* Returns the number of frames that passed since work->lastVsync (analyse window). */
s32 func_005795A0(SntanalysewWork *work)
{
    if ((u32)SYS_GetVsyncCnt() >= work->lastVsync) {
        return (SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
}
