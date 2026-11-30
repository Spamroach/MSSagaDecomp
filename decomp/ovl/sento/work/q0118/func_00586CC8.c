#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SnttekiwEntry { s16 charge; u16 unk2; s32 unk4; } SnttekiwEntry;
typedef struct SnttekiwWork { u8 state; u8 pad1[3]; s32 suspend; s8 tekiNum; s8 slide; s8 anim; s8 fade; SnttekiwEntry teki[5]; s32 camera; u32 lastVsync; } SnttekiwWork;
typedef struct SnttekiwIcon { s16 tex; u16 u; u16 v; u16 w; u16 h; } SnttekiwIcon;
extern u8 tekiHenkanIdx[];
extern char *sntwin_chStatusStr[];
extern SnttekiwIcon D_005C8B98[];
extern u8 D_005C8BB8[];
extern u8 D_005C8C50[];
extern u8 D_005C8CA0[];
extern char D_005C8CB0[][4];
/* code */
/* Draws the enemy status window: frame, per-enemy charge-level tint, status icon, name and action (kodo) with its charge. */
void func_00586CC8(SnttekiwWork *work)
{
    void *tekiData[3];
    WinDrawParam param;
    u8 red[11] = { 0x32, 0x92, 0x92, 0x92, 0xC0, 0xC0, 0xC0, 0xE1, 0xE1, 0xE1, 0xBF };
    u8 green[11] = { 0x32, 0xB4, 0xB4, 0xB4, 0xA3, 0xA3, 0xA3, 0x4B, 0x4B, 0x4B, 0x07 };
    u8 blue[11] = { 0x32, 0x1C, 0x1C, 0x1C, 0x02, 0x02, 0x02, 0x05, 0x05, 0x05, 0x02 };
    SnttekiwEntry *entry;
    B3d2DDrawPrim *panel;
    B3d2DDrawPrim *prim;
    SnttekiwIcon *icon;
    u8 alpha;
    s32 bright;
    s32 kodo;
    s32 camera;
    s32 level;
    s32 mark;
    u16 flags;
    s32 i;

    bright = work->slide * 127 / 4 + 0x80;
    alpha = work->fade * 255 / 8;
    param.unk0 = 0x40D;
    param.unk4 = work->tekiNum * 2;
    param.unk8 = 0x137;
    param.unkC = 0x37;
    param.unk10 = 0xBF;
    param.unk14 = 0x66;
    param.unk18 = bright;
    param.unk1C = alpha;
    param.unk20 = 0x80;
    param.unk24 = NULL;
    param.unk28 = (s32)D_005C8BB8;
    param.unk2C = (s32)D_005C8C50;
    param.unk30 = 0;
    param.unk38 = D_005C8CA0;
    param.unk34 = (s32)D_005C8B98;
    WIN_Draw(&param);
    for (i = 0; i < work->tekiNum; i++) {
        entry = &work->teki[i];
        panel = B3D_Get2DDrawPrim(0x40D + i * 2);
        level = entry->charge > 10 ? 10 : entry->charge;
        if (!(entry->unk4 & 0x40)) {
            panel->color.r = panel->pad1C[8] = red[level] * bright / 255;
            panel->color.g = panel->pad1C[9] = green[level] * bright / 255;
            panel->color.b = panel->pad1C[10] = blue[level] * bright / 255;
        } else {
            panel->color.r = panel->pad1C[8] = red[0] * bright / 255;
            panel->color.g = panel->pad1C[9] = green[0] * bright / 255;
            panel->color.b = panel->pad1C[10] = blue[0] * bright / 255;
        }
        kodo = Sento_GetTekiKodo(tekiHenkanIdx[i] - 6);
        flags = entry->unk2;
        if (flags & 4) {
            mark = 2;
        } else if (flags & 2) {
            mark = 1;
        } else if (flags & 1) {
            mark = 0;
        } else {
            mark = -1;
        }
        RpgNaibu_GetTekiData(tekiHenkanIdx[i], tekiData);
        /* the original call passed int arguments (no s16 narrowing of the height) */
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(0x137, 0x37, 0xBF, (work->tekiNum * 20 + 2) & 0xFFFE, 0);
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x84);
        if (!(entry->unk4 & 0x40)) {
            FSF_SetFontColor(bright, bright, bright, alpha);
        } else {
            FSF_SetFontColor(bright / 2, bright / 2, bright / 2, alpha);
        }
        prim = B3D_Get2DDrawPrim(0x40E + i * 2);
        camera = FSF_ChangeCamera(work->camera);
        if (mark != -1) {
            icon = &D_005C8B98[mark];
            prim->unk28 = win_texHList[icon->tex];
            prim->unk2A = icon->u;
            prim->unk2C = icon->v;
            prim->unk2E = icon->w;
            prim->unk30 = icon->h;
            prim->unk8 |= 1;
            FSF_MoveFocus(1, 34.0f, i * 20 + 3);
            FSF_Print(sntwin_chStatusStr[mark]);
        } else {
            prim->unk8 &= ~1;
            FSF_MoveFocus(1, 13.0f, i * 20 + 3);
            FSF_Print("%s", tekiData[2]);
        }
        if ((u32)kodo >= 5) {
            if ((entry->unk4 & 0x10) || (entry->unk2 & 4)) {
                FSF_MoveFocus(1, 151.0f, i * 20 + 3);
                FSF_Print("\201\176"); /* "×" */
                FSF_SetFontColor(sntwin_numberR[level], sntwin_numberG[level], sntwin_numberB[level], alpha);
                FSF_SetRegion(0xB1, 0xE, 1);
                FSF_MoveFocus(1, 177.0f, i * 20 + 3);
                FSF_PrintNum(entry->charge, 0x4000);
                FSF_SetRegion(0, 0, 0);
            }
            FSF_ChangeCamera(camera);
        } else {
            FSF_SetFontColor(sntwin_numberR[level], sntwin_numberG[level], sntwin_numberB[level], alpha);
            FSF_MoveFocus(1, 147.0f, i * 20 + 3);
            FSF_Print("%s", D_005C8CB0[kodo]);
            FSF_SetRegion(0xB1, 0xE, 1);
            FSF_MoveFocus(1, 177.0f, i * 20 + 3);
            FSF_PrintNum(entry->charge, 0x4000);
            FSF_SetRegion(0, 0, 0);
            FSF_ChangeCamera(camera);
        }
    }
}
