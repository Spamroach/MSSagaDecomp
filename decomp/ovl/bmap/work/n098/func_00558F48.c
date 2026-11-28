#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 unk98; } CptQuadPrim;
/* code */
/* Sets 2D prim `id` to a 171x145 greenish quad whose alpha fades with `level`. */
void func_00558F48(s32 id, s32 level, s32 kind)
{
    CptQuadPrim *prim;

    prim = (CptQuadPrim *)B3D_Get2DDrawPrim(id);
    prim->x[0] = 0.0f;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xE6;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0x80 - level * 14;
    prim->y[0] = 0.0f;
    prim->x[2] = prim->x[1] = 171.0f;
    prim->x[3] = prim->y[1] = prim->x[0];
    prim->y[3] = prim->y[2] = 145.0f;
}
