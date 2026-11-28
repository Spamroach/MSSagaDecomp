#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 pad1[3]; s16 fade; u8 pad6[2]; s32 unk8; u8 padC[8]; u32 lastVsync; } Sub6A2358Work;
extern void func_006A2358(void);
extern s32 func_006A35D8(Sub6A2358Work *work);
extern void func_006A27B0(Sub6A2358Work *work);
extern Task *D_006C6C34;
/* code */
/* Task of the screen set up by func_006A2358: fades it in (8 steps), waits, fades out and deletes itself. */
void func_006A2580(Task *task)
{
    Sub6A2358Work *work = (Sub6A2358Work *)task->state;
    s32 i;
    s32 frames;
    u32 rest;

    switch (work->state) {
    case 0:
        func_006A2358();
        work->lastVsync = SYS_GetVsyncCnt();
        work->state = 1;
        B3D_CreateCamera(0x12);
        ((B3dCameraParam *)B3D_GetCamera(0x12))->flags |= 3;
        break;
    case 1:
        if (work->fade >= 8) {
            work->state = 2;
        }
        break;
    case 2:
        break;
    case 3:
        work->unk8 = 2;
        work->state = 4;
        SNDDRV_StartSound(0xFE);
        break;
    case 4:
        break;
    case 5:
        for (i = 0; i < 9; i++) {
            B3D_UnLink2DDrawPrim(i + 0x297);
        }
        B3D_UnLink2DDrawPrim(0x2A0);
        B3D_UnLink2DDrawPrim(0x2A1);
        B3D_UnLink2DDrawPrim(0x2A2);
        B3D_UnLink2DDrawPrim(0x2A3);
        B3D_UnLink2DDrawPrim(0x2A4);
        break;
    }
    frames = func_006A35D8(work);
    for (i = 0; i < frames; i++) {
        if (work->state < 3) {
            if (work->fade < 8) {
                work->fade++;
            }
        } else if (work->state == 4) {
            if (work->fade > 0) {
                work->fade--;
            }
            if (work->fade == 0) {
                work->state = 5;
            }
        }
        if (work->state == 5) {
            break;
        }
    }
    /* Both arms are the same in the original (probably a wrap-around macro); the compare survives as dead code. */
    rest = SYS_GetVsyncCnt() < work->lastVsync
        ? (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal()
        : (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal();
    if (rest == 0) {
        work->lastVsync = SYS_GetVsyncCnt();
    } else {
        work->lastVsync = SYS_GetVsyncCnt() - rest;
    }
    if (work->state == 5) {
        SYS_DelTask(D_006C6C34);
        B3D_DelCamera(0x12);
        D_006C6C34 = NULL;
    } else {
        func_006A27B0(work);
    }
}
