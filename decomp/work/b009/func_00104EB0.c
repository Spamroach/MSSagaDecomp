#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefFadeWork { s16 speed; u16 count; u16 flags; s16 delay; } SwefFadeWork;
/* code */
#ifndef ABS
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#endif
/* Fade task: steps the fade window's alpha by speed each frame until it reaches its target. */
void func_00104EB0(Task *task)
{
    SwefFadeWork *work;
    B3d2DDrawPrim *prim;
    s32 step;
    s32 target;

    work = (SwefFadeWork *)task->state;
    if (work->delay == 0) {
        work->delay++;
        return;
    }
    prim = B3D_Get2DDrawPrim(work->speed < 0 ? 0x6B4 : 0x6B5);
    if (prim == NULL) {
        return;
    }
    step = ABS(work->speed);
    target = work->speed < 0 ? 0 : 0xFF;
    if (step >= ABS(prim->color.a - target)) {
        if (work->speed >= 0) {
            prim->color.a = 0xFF;
        } else {
            func_00104FB8(task);
        }
    } else if (!(work->flags & 0x8000)) {
        work->count++;
        prim->color.a += work->speed;
    }
}
