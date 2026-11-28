#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlFadeWork { s32 mode; s32 alpha; s32 done; } SlFadeWork;
/* code */
/* Fade panel task: ramps the panel alpha by 50 per frame until fully transparent or opaque, then flags done. */
void func_00520030(Task *task)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (SlFadeWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x71C);
    if (work->mode != 0) {
        if (work->mode != 1) {
            return;
        }
        work->alpha += 50;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
    } else {
        work->alpha -= 50;
        if (work->alpha <= 0) {
            work->mode = 2;
            work->done = 1;
            work->alpha = 0;
        }
    }
    prim->color.a = work->alpha;
}
