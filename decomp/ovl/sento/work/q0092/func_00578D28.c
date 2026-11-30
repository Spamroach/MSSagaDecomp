#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewWork { u8 state; u8 zeneiNum; u8 koeiNum; u8 pad3; s32 unk4; s16 unk8; s16 unkA; s32 unkC; s32 unk10; s32 unk14; u32 lastVsync; } SntanalysewWork;
extern void func_00578AD8(void);
extern void func_00578F20(SntanalysewWork *work);
extern void func_00579560(void);
extern s32 func_005795A0(SntanalysewWork *work);
/* code */
/* Task of the all-units window: opens it, waits for confirm/cancel, animates slide and fade per elapsed frame, and closes it after fading out. */
void func_00578D28(Task *task)
{
    SntanalysewWork *work = (SntanalysewWork *)task->state;
    s32 i;
    s32 frames;
    u32 rest;

    switch (work->state) {
    case 0:
        func_00578AD8();
        work->lastVsync = SYS_GetVsyncCnt();
        work->state = 1;
        break;
    case 1:
        if (sys_padTrig[0] & 0x10) {
            work->unk10 = 3;
            work->state = 2;
        } else if (sys_padTrig[0] & 0x20) {
            work->state = work->unk10 = 2;
        }
        break;
    case 2:
        break;
    }
    frames = func_005795A0(work);
    for (i = 0; i < frames; i++) {
        if (work->unk4 == 1) {
            if (work->unk8 > 0) {
                work->unk8--;
            }
        } else if (work->unk8 < 4) {
            work->unk8++;
        }
        if (work->state < 2) {
            if (work->unkA < 8) {
                work->unkA++;
            }
        } else if (work->state == 3) {
            if (work->unkA > 0) {
                work->unkA--;
            }
            if (work->unkA == 0) {
                work->state = 4;
            }
        }
        if (work->state == 4) {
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
    if (work->state == 4) {
        func_00579560();
        SYS_DelTask(task);
    } else {
        func_00578F20(work);
    }
}
