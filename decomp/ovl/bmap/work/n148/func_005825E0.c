#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapTexQuadPrim { u8 pad0[8]; u16 unk8; s16 id; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 q[4]; s16 unk98; } BmapTexQuadPrim;
extern s32 func_005825E0(B3d2DQuadPrim **out, s32 id, s32 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend);
/* code */
/* Sets up and links a textured w x h 2D quad (prim id) at (x, y) with four vertex colors; stores it in *out. */
s32 func_005825E0(B3d2DQuadPrim **out, s32 id, s32 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend)
{
    BmapTexQuadPrim *prim;
    s32 i;

    prim = (BmapTexQuadPrim *)B3D_Get2DDrawPrim(id);
    if (prim == NULL) {
        return 0;
    }
    prim->unk8 = 0x488D;
    prim->unkD = 1;
    prim->unkC = mode;
    prim->unkF = 3;
    prim->unk98 = -1;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = colors[i];
    }
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = w;
    prim->v[0] = prim->v[1] = 0;
    prim->v[3] = prim->v[2] = h;
    prim->unkE = blend;
    prim->x[0] = prim->x[3] = x;
    prim->x[1] = prim->x[2] = x + w;
    prim->y[0] = prim->y[1] = y;
    prim->y[3] = prim->y[2] = y + h;
    prim->q[0] = prim->q[1] = prim->q[2] = prim->q[3] = 65535.0f;
    B3D_Link2DDrawPrim(id);
    *out = (B3d2DQuadPrim *)prim;
    return 1;
}
