#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnTexRect { s16 texNo; u16 u; u16 v; u16 w; u16 h; } WincmnTexRect;
extern s32 win_camH;
typedef struct WincmnTexEntry { u16 texture; u16 unk2; } WincmnTexEntry;
extern WincmnTexEntry D_005167F0[];
typedef struct WincmnLinkFT4 { B3dRGBA color; s16 unk4; s16 x; s16 y; s16 unkA; u16 unkC; u8 unkE; u8 unkF; } WincmnLinkFT4;
/* code */
/* Sets up 2D draw primitive `id` as a flat textured rectangle at an offset and links it. */
void WINCMN_drawLinkFT4(WincmnTexRect *tex, WincmnLinkFT4 *param, s32 id, s32 offsetX, s32 offsetY)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unkC | 8;
    prim->unkC = win_camH;
    prim->unk28 = D_005167F0[tex->texNo].texture;
    prim->unk2A = tex->u;
    prim->unk2C = tex->v;
    prim->unk2E = tex->w;
    prim->unk30 = tex->h;
    prim->unk32 = -(param->x + offsetX);
    prim->unk34 = -(param->y + offsetY);
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->color.r = param->color.r;
    prim->color.g = param->color.g;
    prim->color.b = param->color.b;
    prim->color.a = param->color.a;
    prim->unkD = param->unkE;
    prim->unkF = param->unkF;
    B3D_Link2DDrawPrim(id);
}
