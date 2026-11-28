#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Task: fades the map overlay prim in (state 0) or out (state 1), then flags the fade as done. */
void func_005414B8(Task *task)
{
    SlFadeWork *work = (SlFadeWork *)task->state;
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(0x6B8);

    switch (work->mode) {
    case 0:
        work->alpha += 0x28;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
        break;
    case 1:
        work->alpha -= 0x28;
        if (work->alpha <= 0) {
            work->done = 1;
            work->mode = 2;
            work->alpha = 0;
        }
        break;
    default:
        return;
    }
    prim->color.a = work->alpha;
}
