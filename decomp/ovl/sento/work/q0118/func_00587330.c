#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SnttekiwEntry { s16 charge; u16 unk2; s32 unk4; } SnttekiwEntry;
typedef struct SnttekiwWork { u8 state; u8 pad1[3]; s32 suspend; s8 tekiNum; s8 slide; s8 anim; s8 fade; SnttekiwEntry teki[5]; s32 camera; u32 lastVsync; } SnttekiwWork;
/* code */
/* Returns the number of frames that passed since the enemy window's lastVsync. */
s32 func_00587330(SnttekiwWork *work)
{
    if ((u32)SYS_GetVsyncCnt() >= work->lastVsync) {
        return (SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
}
