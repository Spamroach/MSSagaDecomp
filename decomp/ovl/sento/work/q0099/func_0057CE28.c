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
extern char D_005CDF90[];
/* code */
/* Draws the escort (koei) party panel: window, then per member slot the open fade, the charge counter animation, its bar colour, the name and the charge digits. */
void func_0057CE28(KoeiwWork *work)
{
    WinDrawParam param;
    KoeiwChara *chara;
    WincmnLinkG4 *g4;
    WinQuadPrim *quad;
    B3d2DDrawPrim *prim;
    s32 bright;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 n;
    s32 oldCamera;
    u8 state;

    bright = work->slide * 127 / 4 + 0x80;
    id = 0x2C8;
    param.unk0 = 0x2C4;
    param.unk4 = 4;
    param.unk8 = 0;
    param.unkC = 0x150;
    param.unk10 = 0x200;
    param.unk14 = 0x70;
    param.unk18 = bright;
    param.unk1C = 0xFF;
    param.unk20 = 0x80;
    param.unk24 = D_005C73A0;
    param.unk28 = (s32)D_005C73B8;
    param.unk2C = (s32)D_005C7450;
    param.unk38 = D_005C74C0;
    param.unk30 = 0;
    param.unk34 = (s32)D_005C7330;
    WIN_Draw(&param);
    for (i = 0; i < work->count; i++) {
        chara = &work->chara[i];
        if (chara->state == 0) {
            if (chara->unk14 < 0) {
                chara->unk14++;
            } else {
                chara->state = 1;
            }
        }
        state = chara->state;
        if (state == 0 || state == 3) {
            continue;
        }
        if (state < 2) {
            if (chara->unk14 < 8) {
                chara->unk14++;
            }
        } else if (state == 2) {
            chara->state = 3;
            chara->unk14 = 0;
        }
        if (chara->state == 3) {
            continue;
        }
        if (chara->unk3 > 0) {
            chara->unk3--;
            if (chara->nowCharge < chara->maxCharge) {
                chara->nowCharge++;
            }
        } else if (chara->unk3 < 0) {
            chara->unk3++;
            if (chara->nowCharge > 0) {
                chara->nowCharge--;
            }
        }
        typeNo = 4;
        g4Count = 2;
        for (n = 0; n < 3; n++) {
            switch (D_005C74C0[typeNo++]) {
            case 1:
                g4 = &D_005C73B8[g4Count++];
                quad = (WinQuadPrim *)B3D_Get2DDrawPrim(id);
                quad->unk8 |= 1;
                quad->color[0].r = g4->color[0].r * bright / 255;
                quad->color[1].r = g4->color[3].r * bright / 255;
                quad->color[2].r = g4->color[2].r * bright / 255;
                quad->color[3].r = g4->color[1].r * bright / 255;
                quad->color[0].g = g4->color[0].g * bright / 255;
                quad->color[1].g = g4->color[3].g * bright / 255;
                quad->color[2].g = g4->color[2].g * bright / 255;
                quad->color[3].g = g4->color[1].g * bright / 255;
                quad->color[0].b = g4->color[0].b * bright / 255;
                quad->color[1].b = g4->color[3].b * bright / 255;
                quad->color[2].b = g4->color[2].b * bright / 255;
                quad->color[3].b = g4->color[1].b * bright / 255;
                break;
            case 2:
                prim = B3D_Get2DDrawPrim(id);
                prim->unk8 |= 1;
                prim->color.r = sntwin_numberR[chara->nowCharge] * bright / 255;
                prim->color.g = sntwin_numberG[chara->nowCharge] * bright / 255;
                prim->color.b = sntwin_numberB[chara->nowCharge] * bright / 255;
                break;
            }
            id++;
        }
        WINCMN_SetUVWH_NO((WinNoUvwh *)&D_005C7330[1], chara->prim + 1, chara->nowCharge, 2);
        FSF_SetDispArea(chara->x, chara->y, 0x90, 0x14, 0);
        oldCamera = FSF_ChangeCamera(work->camera);
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x83);
        FSF_SetFontColor(bright, bright, bright, 0xFF);
        FSF_MoveFocus(0, chara->x + 4.0f, chara->y + 1.0f);
        FSF_Print(chara->name);
        FSF_MoveFocus(0, chara->x + 104.0f, chara->y + 1.0f);
        FSF_Print(D_005CDF90);
        FSF_ChangeCamera(oldCamera);
    }
}
