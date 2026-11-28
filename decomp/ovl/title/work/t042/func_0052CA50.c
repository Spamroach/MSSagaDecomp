#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct TitleFadePrimWork { s32 state; s32 alpha; s32 done; } TitleFadePrimWork;
extern Task *D_00545EB4;
extern void func_0052CB60(Task *task);
/* code */
/* Starts the full-screen fade prim task: fading in (visible != 0) or fading out. */
void func_0052CA50(s8 fadeIn)
{
    TitleFadePrimWork *work;
    B3d2DDrawPrim *prim;

    D_00545EB4 = SYS_RgstTask(func_0052CB60, sizeof(TitleFadePrimWork), 0xFF);
    work = (TitleFadePrimWork *)D_00545EB4->state;
    work->done = 0;
    prim = B3D_Get2DDrawPrim(0x5F3);
    prim->unkC = 3;
    prim->unk8 = 0xF81;
    prim->unkE = 0xFF;
    prim->unkD = 1;
    prim->unkF = 3;
    prim->unk28 = -1;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk30 = prim->unk2E = 0x200;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5F3);
    if (fadeIn == 0) {
        prim->color.a = 0;
        work->state = 1;
        work->alpha = 0;
    } else {
        prim->color.a = 0xFF;
        work->alpha = 0xFF;
        work->state = 0;
    }
}
