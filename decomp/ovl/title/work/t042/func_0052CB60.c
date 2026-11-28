#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct TitleFadePrimWork { s32 state; s32 alpha; s32 done; } TitleFadePrimWork;
/* code */
/* Task: steps the fade prim's alpha down (state 0) or up (state 1) until finished. */
void func_0052CB60(Task *task)
{
    TitleFadePrimWork *work;
    B3d2DDrawPrim *prim;

    work = (TitleFadePrimWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x5F3);
    if (work->state != 0) {
        if (work->state != 1) {
            return;
        }
        work->alpha += 0xF;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->state = 2;
            work->done = 1;
        }
    } else {
        work->alpha -= 0xF;
        if (work->alpha <= 0) {
            work->state = 2;
            work->done = 1;
            work->alpha = 0;
        }
    }
    prim->color.a = work->alpha;
}
