#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Sets up and links a map window 2D prim at (x, y) with the given size. */
void func_00540CF8(s32 id, s32 layer, s16 x, s16 y, s16 width, s16 height)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(id);

    prim->unk8 = 0xF81;
    prim->unkC = layer;
    prim->unkD = 1;
    prim->unkE = 0;
    prim->unkF = 0;
    prim->color.r = 0;
    prim->color.g = 0x43;
    prim->color.b = 0x4C;
    prim->color.a = 0x80;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = width;
    prim->unk30 = height;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = x;
    prim->y = y;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(id);
}
