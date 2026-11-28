#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* code */
/* Task: pulses the alpha of the five title menu prims between 0x60 and 0xFF. */
void func_0052C998(Task *task)
{
    TitleBlinkWork *work;
    s32 alpha;

    work = (TitleBlinkWork *)task->state;
    if (work->dir == 0) {
        work->alpha += 4;
    } else {
        work->alpha -= 4;
    }
    alpha = work->alpha;
    if (alpha >= 0xFF) {
        if (alpha >= 0x140) {
            work->dir = 1;
        }
        alpha = 0xFF;
    } else if (alpha < 0x61) {
        if (alpha < 0x41) {
            work->dir = 0;
        }
        alpha = 0x60;
    }
    B3D_Get2DDrawPrim(0x5EA)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5EC)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5ED)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5F0)->color.a = alpha;
    B3D_Get2DDrawPrim(0x5F1)->color.a = alpha;
}
