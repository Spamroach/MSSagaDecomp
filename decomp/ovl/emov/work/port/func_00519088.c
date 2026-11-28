#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
typedef struct SlFadeWork { s32 mode; s32 alpha; s32 done; } SlFadeWork;
/* code */
/* Fade task: steps the cover alpha by 50 per frame (mode 0 down, mode 1 up) and flags completion. */
void func_00519088(Task *task)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (SlFadeWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x71C);
    switch (work->mode) {
    case 1:
        work->alpha += 50;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
        break;
    case 0:
        work->alpha -= 50;
        if (work->alpha <= 0) {
            work->mode = 2;
            work->done = 1;
            work->alpha = 0;
        }
        break;
    default:
        return;
    }
    prim->color.a = work->alpha;
}
