#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiSelWinWork { u8 state; u8 unk1; s8 unk2; s8 slide; s8 fade; s8 blink; u8 members[6]; s32 suspend; s32 unk10; s32 camera; u32 lastVsync; } KoeiSelWinWork;
extern void SNTALLW_DrawFontPlayerInfo(s32 no, f32 x, f32 y);
extern u8 D_005C76B8[];
extern u8 D_005C74D0[];
extern u8 D_005C74E8[];
extern WinG4Def D_005C7678[];
extern u8 D_005C7698[];
/* code */
/* Draws the escort select window: frame, unused rows hidden, the pulsing cursor on the selected row and the unit lines. */
void func_0057D910(KoeiSelWinWork *work)
{
    WinDrawParam param;
    WinG4Def *def;
    B3d2DDrawQuad *quad;
    B3d2DDrawPrim *prim;
    s32 bright;
    s32 alpha;
    s32 id;
    s32 i;
    s32 j;
    s32 slot;
    s32 oldCamera;
    f32 top;

    bright = work->slide * 127 / 4 + 0x80;
    alpha = work->fade * 255 / 8;
    param.unk0 = 0x2D1;
    param.unk4 = 0x19;
    param.unk8 = 8;
    param.unkC = 0xA5;
    param.unk10 = 0x1F0;
    param.unk14 = work->unk1 * 42 + 18;
    param.unk18 = bright;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_005C74E8;
    param.unk28 = (s32)D_005C7678;
    param.unk2C = (s32)D_005C7698;
    param.unk30 = 0;
    param.unk38 = D_005C76B8;
    param.unk34 = (s32)D_005C74D0;
    WIN_Draw(&param);

    id = 0x2D7;
    for (i = 0; i < 3 - work->unk1; i++) {
        prim = B3D_Get2DDrawPrim(id--);
        prim->unk8 &= ~1;
    }
    id = 0x2E8;
    for (i = 0; i < 3 - work->unk1; i++) {
        for (j = 0; j < 5; j++) {
            prim = B3D_Get2DDrawPrim(id--);
            prim->unk8 &= ~1;
        }
    }
    B3D_Get2DDrawPrim(0x2D1)->unk30 = work->unk1 * 42 + 18;
    id = 0x2D2;
    for (i = 0; i < 2; i++) {
        B3D_Get2DDrawPrim(id++)->unk30 = work->unk1 * 42 + 2;
    }

    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x2E9);
    def = D_005C7678;
    if (work->blink < 0x20) {
        quad->colors[0].r = def->colors[0].r * work->blink / 32 * bright / 255;
        quad->colors[1].r = def->colors[3].r * work->blink / 32 * bright / 255;
        quad->colors[2].r = def->colors[2].r * work->blink / 32 * bright / 255;
        quad->colors[3].r = def->colors[1].r * work->blink / 32 * bright / 255;
        quad->colors[0].g = def->colors[0].g * work->blink / 32 * bright / 255;
        quad->colors[1].g = def->colors[3].g * work->blink / 32 * bright / 255;
        quad->colors[2].g = def->colors[2].g * work->blink / 32 * bright / 255;
        quad->colors[3].g = def->colors[1].g * work->blink / 32 * bright / 255;
        quad->colors[0].b = def->colors[0].b * work->blink / 32 * bright / 255;
        quad->colors[1].b = def->colors[3].b * work->blink / 32 * bright / 255;
        quad->colors[2].b = def->colors[2].b * work->blink / 32 * bright / 255;
        quad->colors[3].b = def->colors[1].b * work->blink / 32 * bright / 255;
    } else {
        quad->colors[0].r = def->colors[0].r * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[1].r = def->colors[3].r * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[2].r = def->colors[2].r * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[3].r = def->colors[1].r * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[0].g = def->colors[0].g * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[1].g = def->colors[3].g * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[2].g = def->colors[2].g * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[3].g = def->colors[1].g * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[0].b = def->colors[0].b * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[1].b = def->colors[3].b * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[2].b = def->colors[2].b * (0x40 - work->blink) / 32 * bright / 255;
        quad->colors[3].b = def->colors[1].b * (0x40 - work->blink) / 32 * bright / 255;
    }
    top = def->y + 0xA5 + work->unk2 * 42;
    quad->y[0] = top;
    quad->y[1] = top;
    quad->y[3] = quad->y[2] = top + def->h;

    FSF_SetDispArea(8, 0xA5, 0x1F0, work->unk1 * 42 + 18, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x96);
    FSF_SetFontColor(bright, bright, bright, alpha);
    oldCamera = FSF_ChangeCamera(work->camera);
    for (i = 0; i < work->unk1; i++) {
        /* find the party slot of the i-th escort */
        for (slot = 0; slot < 6 && (GLB_DATA->unkB89[slot] == 0xFF || GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0 != work->members[i]); slot++) {
        }
        SNTALLW_DrawFontPlayerInfo(slot, 2.0f, i * 42 + 16);
    }
    FSF_ChangeCamera(oldCamera);
}
