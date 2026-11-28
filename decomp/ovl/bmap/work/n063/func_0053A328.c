#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Sets up and links the full-screen gradient quad (2D prim 0x6A6) of the town effect. */
void func_0053A328(void)
{
    B3d2DQuadPrim *prim;

    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6A6);
    prim->unkF = 3;
    prim->colors[0].r = 0xDC;
    prim->unkE = 0;
    prim->unk8 = 0x4885;
    prim->colors[2].a = 0;
    prim->colors[0].g = 0xDC;
    prim->colors[0].b = 0xFF;
    prim->colors[0].a = 0x28;
    prim->colors[1].r = 0xDC;
    prim->unkD = 1;
    prim->colors[3].a = 0;
    prim->unkC = 3;
    prim->colors[1].g = 0xDC;
    prim->colors[1].b = 0xFF;
    prim->colors[2].r = 0xFF;
    prim->colors[2].g = 0xFF;
    prim->colors[2].b = 0xFF;
    prim->colors[3].r = 0xFF;
    prim->colors[3].g = 0xFF;
    prim->colors[1].a = 0x28;
    prim->colors[3].b = 0xFF;
    prim->x[0] = 0.0f;
    prim->q[0] = 65535.0f;
    prim->x[1] = 512.0f;
    prim->y[0] = 0.0f;
    prim->y[1] = 0.0f;
    prim->q[1] = 65535.0f;
    prim->unk98 = -1;
    prim->y[2] = 300.0f;
    prim->x[2] = 512.0f;
    prim->x[3] = 0.0f;
    prim->q[2] = 65535.0f;
    prim->y[3] = 300.0f;
    prim->q[3] = 65535.0f;
    B3D_Link2DDrawPrim(0x6A6);
}
