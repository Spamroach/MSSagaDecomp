#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern void func_00579A40(void);
extern void func_00579D08(Sub6A2358Work *work);
extern void func_00579B38(Task *task);
/* code */
/* Task of the analyse window: sets it up, waits for a button of padMask, fades it in and out and deletes itself. */
void func_00579B38(Task *task)
{
    Sub6A2358Work *work = (Sub6A2358Work *)D_00601750->state;
    s32 i;
    s32 frames;
    u32 rest;

    switch (work->state) {
    case 0:
        func_00579A40();
        work->lastVsync = SYS_GetVsyncCnt();
        work->state = 1;
        break;
    case 1:
        if (work->padMask & sys_padTrig[0]) {
            work->state = work->padData = 2;
            SNDDRV_StartSound(0xFE);
        }
        break;
    case 2:
        break;
    }
    frames = func_0057A6F0(work);
    for (i = 0; i < frames; i++) {
        if (work->state < 2) {
            if (work->fade < 8) {
                work->fade++;
            }
        } else if (work->state == 2) {
            if (work->fade > 0) {
                work->fade--;
            }
            if (work->fade == 0) {
                work->state = 3;
            }
        }
        if (work->state == 3) {
            break;
        }
    }
    rest = SYS_GetVsyncCnt() < work->lastVsync
        ? (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal()
        : (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal();
    if (rest == 0) {
        work->lastVsync = SYS_GetVsyncCnt();
    } else {
        work->lastVsync = SYS_GetVsyncCnt() - rest;
    }
    if (work->state == 3) {
        SYS_DelTask(task);
        func_0057A6B8();
        D_00601750 = NULL;
    } else {
        func_00579D08(work);
    }
}
