#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnTexRect { s16 texNo; u16 u; u16 v; u16 w; u16 h; } WincmnTexRect;
extern s32 win_camH;
typedef struct WinQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA color[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; u8 pad88[0x10]; s16 unk98; } WinQuadPrim;
typedef struct WincmnTexEntry { u16 texture; u16 unk2; } WincmnTexEntry;
extern WincmnTexEntry D_005167F0[];
typedef struct WincmnLinkGT4 { B3dRGBA color[4]; u8 pad10[8]; u16 unk18; u8 unk1A; u8 unk1B; } WincmnLinkGT4;
/* code */
/* Sets up 2D draw primitive `id` as a gouraud textured quad and links it. */
void WINCMN_drawLinkGT4(WincmnTexRect *tex, WincmnLinkGT4 *param, s32 id)
{
    WinQuadPrim *prim = (WinQuadPrim *)B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unk18;
    prim->unkC = win_camH;
    prim->unk98 = D_005167F0[tex->texNo].texture;
    prim->u[0] = tex->u;
    prim->v[0] = tex->v;
    prim->u[1] = tex->u + tex->w;
    prim->v[1] = tex->v;
    prim->u[2] = prim->u[1];
    prim->v[2] = tex->v + tex->h;
    prim->u[3] = prim->u[0];
    prim->v[3] = prim->v[2];
    prim->color[0].r = param->color[0].r;
    prim->color[1].r = param->color[3].r;
    prim->color[2].r = param->color[2].r;
    prim->color[3].r = param->color[1].r;
    prim->color[0].g = param->color[0].g;
    prim->color[1].g = param->color[3].g;
    prim->color[2].g = param->color[2].g;
    prim->color[3].g = param->color[1].g;
    prim->color[0].b = param->color[0].b;
    prim->color[1].b = param->color[3].b;
    prim->color[2].b = param->color[2].b;
    prim->color[3].b = param->color[1].b;
    prim->color[0].a = param->color[0].a;
    prim->color[1].a = param->color[3].a;
    prim->color[2].a = param->color[2].a;
    prim->color[3].a = param->color[1].a;
    prim->unkD = param->unk1A;
    prim->unkF = param->unk1B;
    B3D_Link2DDrawPrim(id);
}
