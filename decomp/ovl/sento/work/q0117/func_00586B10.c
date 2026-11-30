#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SnttekiwEntry { s16 charge; u16 unk2; s32 unk4; } SnttekiwEntry;
typedef struct SnttekiwWork { u8 state; u8 pad1[3]; s32 suspend; s8 tekiNum; s8 slide; s8 anim; s8 fade; SnttekiwEntry teki[5]; s32 camera; u32 lastVsync; } SnttekiwWork;
extern s32 func_00587330(SnttekiwWork *work);
extern void func_00586CC8(SnttekiwWork *work);
/* code */
/* Enemy status window task: runs the slide, cursor blink and fade per frame, then draws or deletes itself. */
void func_00586B10(Task *task)
{
    SnttekiwWork *work = (SnttekiwWork *)task->state;
    s32 frames;
    s32 i;
    s32 prim;
    u32 rest;

    frames = func_00587330(work);
    for (i = 0; i < frames; i++) {
        if (work->suspend == 1) {
            if (work->slide > 0) {
                work->slide--;
            }
            work->anim = 0x20;
        } else {
            if (work->slide < 4) {
                work->slide++;
            }
            work->anim = (work->anim + 1) % 64;
        }
        if (work->state == 0) {
            if (work->fade < 8) {
                work->fade++;
            }
        } else if (work->state == 1) {
            if (work->fade > 0) {
                work->fade--;
            }
            if (work->fade == 0) {
                work->state = 2;
            }
        }
    }
    if (work->state == 2) {
        for (prim = 0x40D; prim < 0x417; prim++) {
            B3D_UnLink2DDrawPrim(prim);
        }
        SYS_DelTask(task);
        D_00602870 = NULL;
        return;
    }
    func_00586CC8(work);
    rest = SYS_GetVsyncCnt() < work->lastVsync
        ? (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal()
        : (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal();
    if (rest == 0) {
        work->lastVsync = SYS_GetVsyncCnt();
    } else {
        work->lastVsync = SYS_GetVsyncCnt() - rest;
    }
}
