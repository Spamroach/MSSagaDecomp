#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; s8 unk5; s8 unk6; s8 unk7; s8 unk8; s8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; u32 unk40; } SntCmdWork;
extern Task *D_00602858[3];
extern void func_00582890(SntCmdWork *work);
extern void func_00582D40(SntCmdWork *work);
extern void func_00582E60(SntCmdWork *work);
extern void func_005838C0(SntCmdWork *work);
extern s32 func_00583908(SntCmdWork *work);
/* code */
/* Battle command menu task: cursor and shortcut input, animation steps, draw and frame pacing. */
void func_00582918(Task *task)
{
    SntCmdWork *work;
    u8 cmdTbl[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    s8 keyTbl[4] = { -1, 4, 5, 6 };
    u16 pad;
    u8 key;
    s32 cmd;
    s32 steps;
    s32 i;
    u32 rest;

    work = (SntCmdWork *)task->state;
    switch (work->state) {
    case 0:
        func_00582890(work);
        work->state = 1;
        work->unk40 = SYS_GetVsyncCnt();
        break;
    case 1:
        if (work->disp == 0) {
            break;
        }
        if (sys_padRepeat[0] & 0x1000) {
            if (work->unk3 != 0 || (sys_padTrig[0] & 0x1000)) {
                work->unk3 = (work->unk3 + 3) % 4;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            if (work->unk3 != 3 || (sys_padTrig[0] & 0x4000)) {
                work->unk3 = (work->unk3 + 1) % 4;
                SNDDRV_StartSound(0xFC);
            }
        } else {
            pad = sys_padTrig[0];
            if (pad & 0x8000) {
                if (work->unk9 != -1) {
                    work->unk9 = -1;
                    work->unk2 = 1 - work->unk2;
                    SNDDRV_StartSound(0xFC);
                }
            } else if (pad & 0x2000) {
                if (work->unk9 != 1) {
                    work->unk9 = 1;
                    work->unk2 = 1 - work->unk2;
                    SNDDRV_StartSound(0xFC);
                }
            } else if (pad & 0x80) {
                key = GLB_DATA->unk22574;
                if (key != 0) {
                    if (work->cmdOk[keyTbl[key]] == 0) {
                        work->unk4 = keyTbl[key];
                        work->result = 1;
                        work->state = 2;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                }
            } else if (pad & 0x4) {
                key = GLB_DATA->unk22575;
                if (key != 0) {
                    if (work->cmdOk[keyTbl[key]] == 0) {
                        work->unk4 = keyTbl[key];
                        work->result = 1;
                        work->state = 2;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                }
            } else if (pad & 0x8) {
                key = GLB_DATA->unk22576;
                if (key != 0) {
                    if (work->cmdOk[keyTbl[key]] == 0) {
                        work->unk4 = keyTbl[key];
                        work->result = 1;
                        work->state = 2;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                }
            } else if (pad & 0x10) {
                work->result = 3;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else if (pad & 0x20) {
                work->state = work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (pad & 0x40) {
                cmd = work->unk2 * 4 + work->unk3;
                if (work->cmdOk[cmd] == 0) {
                    work->unk4 = cmd;
                    work->result = 1;
                    work->state = 2;
                    SNDDRV_StartSound(0xFD);
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        }
        break;
    case 2:
        break;
    }
    if (work->result == -1) {
        work->unk4 = cmdTbl[work->unk2 * 4 + work->unk3];
    }
    if (work->state != 4) {
        steps = func_00583908(work);
        for (i = 0; i < steps; i++) {
            func_00582D40(work);
            if (work->state == 4) {
                break;
            }
        }
        if (work->state != 4) {
            func_00582E60(work);
        } else {
            func_005838C0(work);
            SYS_DelTask(task);
            D_00602858[work->id] = NULL;
        }
    }
    /* keep the frame start on a multiple of the vsync interval (the counter may wrap) */
    if ((u32)SYS_GetVsyncCnt() < work->unk40) {
        rest = ((u32)SYS_GetVsyncCnt() + (0xFFFFFFFF - work->unk40) + 1) % SYS_GetVsyncVal();
    } else {
        rest = ((u32)SYS_GetVsyncCnt() - work->unk40) % SYS_GetVsyncVal();
    }
    if (rest == 0) {
        work->unk40 = SYS_GetVsyncCnt();
    } else {
        work->unk40 = SYS_GetVsyncCnt() - rest;
    }
}
