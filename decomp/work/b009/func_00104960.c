#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MenuPanelInfo { u8 pad0[3]; u8 kind; } MenuPanelInfo;
typedef struct MenuPanel { u8 pad0[0x38]; MenuPanelInfo *info; } MenuPanel;
/* Textured-quad view of a 2D draw primitive (the vertex area is padding in B3d2DDrawPrim). */
typedef struct B3d2DDrawQuad { u8 pad0[0x18]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 unk98; } B3d2DDrawQuad;
extern const B3dRGBA D_003B3480;
extern s8 D_003C9CA0;
extern s8 D_003C9CA2;
extern s8 D_003C9CA3;
/* code */
/* Sets up panel cell "index"'s quad primitive (grid position from the cell size) and links it. */
s32 func_00104960(MenuPanel *panel, s32 index)
{
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    f32 left;
    f32 top;

    prim = B3D_Get2DDrawPrim(index + 0x6F9);
    quad = (B3d2DDrawQuad *)prim;
    prim->unkC = 0x17;
    prim->unk8 = 0x4804;
    prim->unkF = 3;
    prim->unkE = 0x82;
    prim->unkD = 1;
    quad->unk98 = 0x4B;
    for (i = 0; i < 4; i++) {
        quad->colors[i] = D_003B3480;
    }
    quad->x[0] = left = (index % D_003C9CA0) * D_003C9CA2;
    quad->y[0] = top = (index / D_003C9CA0) * D_003C9CA3;
    quad->x[1] = left + D_003C9CA2;
    quad->y[1] = top;
    quad->x[2] = left + D_003C9CA2;
    quad->y[2] = top + D_003C9CA3;
    quad->x[3] = left;
    quad->y[3] = top + D_003C9CA3;
    quad->z[0] = quad->z[1] = quad->z[2] = quad->z[3] = 65535.0f;
    for (i = 0; i < 4; i++) {
        quad->u[i] = quad->x[i];
        quad->v[i] = quad->y[i];
        quad->x[i] -= 0.5f;
        quad->y[i] -= 0.5f;
    }
    B3D_Link2DDrawPrim(index + 0x6F9);
    return 1;
}
