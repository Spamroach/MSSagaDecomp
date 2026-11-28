#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005C9FD0[];
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
extern u8 D_005C9FB8[];
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
/* code */
/* Fade task step: draws the full-screen panel and ramps its alpha down over work->unkC frames. */
void func_005897B8(Task *task)
{
    WinDrawParam param;
    TitleFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (TitleFadeWork *)task->state;
    param.unk0 = work->unk2;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = 0;
    param.unk20 = 0xFF;
    param.unk24 = D_005C9FB8;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_005C9FD0;
    WIN_Draw(&param);
    prim = B3D_Get2DDrawPrim(work->unk2);
    prim->unk48 = 65535.0f;
    if (work->unk0 < work->unkC) {
        prim->color.a = ~(work->unk0 * 0xFF / (work->unkC - 1));
        if (work->flag != 0) {
            work->unk0++;
        }
    } else {
        prim->color.a = 0;
        work->unk14 = 1;
    }
}
