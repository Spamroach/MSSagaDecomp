#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffFadeWork { s32 mode; s32 alpha; s32 done; } StaffFadeWork;
extern Task *D_00519D8C;
/* code */
/* Fade task: steps the cover alpha by 10 per frame (mode 0 down, mode 1 up) and flags completion. */
void func_00517FD0(Task *task)
{
    StaffFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (StaffFadeWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x5EA);
    switch (work->mode) {
    case 1:
        work->alpha += 10;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
        break;
    case 0:
        work->alpha -= 10;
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
