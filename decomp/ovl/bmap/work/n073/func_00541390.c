#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_005414B8(Task *task);
/* code */
/* Starts the fade task of the map overlay prim: fades out from black if fromBlack, else fades in. */
void func_00541390(s8 fromBlack)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    D_00630F58 = SYS_RgstTask(func_005414B8, 0xC, 0xFF);
    work = (SlFadeWork *)D_00630F58->state;
    work->done = 0;
    ((B3dCameraParam *)B3D_GetCamera(0x16))->flags |= 1;
    prim = B3D_Get2DDrawPrim(0x6B8);
    prim->unk8 = 0x981;
    prim->unkC = 0x16;
    prim->unkD = 1;
    prim->unkE = 0xFF;
    prim->unkF = 3;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x1C0;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x6B8);
    if (fromBlack == 0) {
        prim->color.a = 0;
        work->alpha = 0;
        work->mode = 0;
    } else {
        prim->color.a = 0xFF;
        work->alpha = 0xFF;
        work->mode = 1;
    }
}
