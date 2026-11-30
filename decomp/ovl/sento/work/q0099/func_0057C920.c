#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiwChara { u8 state; u8 unk1; u8 chara; s8 unk3; char name[0xE]; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; u8 pad1A[2]; f32 x; f32 y; } KoeiwChara;
typedef struct KoeiwWork { u8 state; u8 pad1; s16 count; s16 slide; u8 pad6[2]; KoeiwChara chara[3]; s32 suspend; s32 camera; } KoeiwWork;
extern u8 D_005C74C0[];
extern WincmnTexRect D_005C7330[];
extern u8 D_005C73A0[];
extern WincmnLinkG4 D_005C73B8[];
extern WincmnLinkFT4 D_005C7450[];
extern s32 D_005CDF88[];
/* code */
/* Creates the 2D prims of the escort (koei) party panel: the window frame and three parts per member slot. */
void func_0057C920(void)
{
    WinDrawInitParam param;
    KoeiwWork *work;
    s32 slot;
    s32 id;
    s32 typeNo;
    s32 g4Count;
    s32 ft4Count;
    s32 n;
    s16 baseX;
    s32 offsetX;
    s32 offsetY;
    WincmnLinkG4 *g4;
    WincmnLinkFT4 *ft4;
    WincmnTexRect *tex;
    WinQuadPrim *quad;
    B3d2DDrawPrim *prim;
    s16 width;
    f32 pos;
    s32 *rowY;
    f32 top;
    f32 right;
    f32 bottom;

    id = 0x2C8;
    offsetX = -0x48;
    offsetY = -4;
    work = (KoeiwWork *)D_00601B60->state;
    param.unk0 = work->camera;
    param.unk4 = 0x2C4;
    param.unk8 = 0x200;
    param.unkC = 0x70;
    param.unk10 = 4;
    param.unk14 = D_005C74C0;
    param.unk18 = (s32)D_005C7330;
    param.unk1C = D_005C73A0;
    param.unk20 = (s32)D_005C73B8;
    param.unk24 = (s32)D_005C7450;
    param.unk28 = 0;
    WIN_DrawInit(&param);
    rowY = D_005CDF88;
    for (slot = 0; slot < 3; slot++) {
        typeNo = 4;
        g4Count = 2;
        ft4Count = 1;
        baseX = slot * 0x94 + 0x7E;
        for (n = 0; n < 3; n++) {
            switch (D_005C74C0[typeNo++]) {
            case 1:
                g4 = &D_005C73B8[g4Count++];
                quad = (WinQuadPrim *)B3D_Get2DDrawPrim(id);
                quad->unk8 = g4->unk1A;
                quad->unkC = work->camera;
                quad->unk98 = -1;
                quad->color[0].r = g4->color[0].r;
                quad->color[1].r = g4->color[3].r;
                quad->color[2].r = g4->color[2].r;
                quad->color[3].r = g4->color[1].r;
                quad->color[0].g = g4->color[0].g;
                quad->color[1].g = g4->color[3].g;
                quad->color[2].g = g4->color[2].g;
                quad->color[3].g = g4->color[1].g;
                quad->color[0].b = g4->color[0].b;
                quad->color[1].b = g4->color[3].b;
                quad->color[2].b = g4->color[2].b;
                quad->color[3].b = g4->color[1].b;
                quad->color[0].a = g4->color[0].a;
                quad->color[1].a = g4->color[3].a;
                quad->color[2].a = g4->color[2].a;
                quad->color[3].a = g4->color[1].a;
                quad->x[0] = pos = g4->x + (baseX + offsetX);
                quad->y[0] = top = g4->y + 0x1A1;
                quad->z[0] = 65535.0f;
                width = g4->w;
                quad->y[1] = top;
                quad->z[1] = 65535.0f;
                quad->x[2] = quad->x[1] = right = pos + width;
                quad->y[3] = quad->y[2] = bottom = top + (s16)g4->h;
                quad->z[2] = 65535.0f;
                quad->x[3] = pos;
                quad->z[3] = 65535.0f;
                quad->unkE = -g4->unk18 - 0x80;
                quad->unkF = g4->unk1D;
                quad->unkD = g4->unk1C;
                break;
            case 2:
                ft4 = &D_005C7450[ft4Count++];
                tex = &D_005C7330[ft4->unk4];
                prim = B3D_Get2DDrawPrim(id);
                prim->unk8 = ft4->unkC;
                pos = *rowY;
                prim->unkC = win_camH;
                prim->unk28 = D_005167F0[tex->texNo].texture;
                prim->unk2A = tex->u;
                prim->unk2C = tex->v;
                prim->unk2E = tex->w;
                prim->unk30 = tex->h;
                prim->unk32 = -(ft4->x + offsetX);
                prim->unk34 = -(ft4->y + offsetY);
                prim->unk38 = 1.0f;
                prim->x = baseX;
                prim->y = pos;
                prim->unk3C = 0;
                prim->color.r = 0xFF;
                prim->color.g = 0xFF;
                prim->color.b = 0xFF;
                prim->color.a = 0xFF;
                prim->unk48 = 65535.0f;
                prim->unkE = -ft4->unkA - 0x80;
                prim->unkF = ft4->unkF;
                prim->unkD = ft4->unkE;
                break;
            }
            B3D_Link2DDrawPrim(id);
            id++;
        }
    }
}
