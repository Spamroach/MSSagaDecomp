#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 unk18; s32 top; s32 unk20; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
/* code */
/* Returns the number of frames that passed since the selection list's last update. */
s32 func_00581E48(SellistWork *work)
{
    if ((u32)SYS_GetVsyncCnt() >= (u32)work->startVsync) {
        return (u32)(SYS_GetVsyncCnt() - work->startVsync) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->startVsync) / SYS_GetVsyncVal();
}
