#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; s8 unk5; s8 unk6; s8 unk7; s8 unk8; s8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; u32 unk40; } SntCmdWork;
/* code */
/* Returns the number of frames that passed since work->unk40 (the menu's start vsync count). */
s32 func_00583908(SntCmdWork *work)
{
    if ((u32)SYS_GetVsyncCnt() >= work->unk40) {
        return (SYS_GetVsyncCnt() - work->unk40) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->unk40) / SYS_GetVsyncVal();
}
