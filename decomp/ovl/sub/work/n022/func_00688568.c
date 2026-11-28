#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubBaseWindowWork { s8 kill; u8 bright; u8 alpha; u8 visible; s16 x; s16 y; s16 w; s16 h; u8 cursorOn; u8 padD; s16 cursorX; s16 cursorY; s16 cursorW; s16 cursorH; u8 cursorBright; u8 scrollOn; f32 scrollBarLen; f32 scrollBarPos; s16 scrollY; s16 scrollH; s32 layer; u8 noTitle; u8 pad29[3]; s32 camera; u16 primBase; s8 hasScroll; s8 hasCursor; s8 init; u8 pad35; s16 prims[12]; } SubBaseWindowWork;
typedef struct ConfigWindowWork { s8 unk0; s8 cursor; s8 values[9]; s8 saved[9]; s8 unk14; s8 blinkDir[2]; s8 blink[2]; s8 unk19; s8 unk1A; s8 unk1B; s32 mode; s32 unk20; Task *unk24; } ConfigWindowWork;
typedef struct SubConfigSave { u8 pad0[0x2573]; u8 unk2573; u8 unk2574; u8 unk2575; u8 unk2576; u8 unk2577; u8 unk2578; u8 pad2579[0x33]; u8 unk25AC; } SubConfigSave;
#define SUB_CONFIG_SAVE ((SubConfigSave *)0x01FFD000)
typedef struct ConfigWindowRect { s16 x; s16 y; s16 w; s16 h; } ConfigWindowRect;
extern Task *BaseWindowOpen(u16 priority);
extern s32 D_006A6C84;
extern char *D_006A6BD0[9][5];
extern const ConfigWindowRect D_006ADF90[5];
extern const B3dRGBA D_006ADFB8[8];
extern const s8 D_006ADFD8[6][4];
extern const s8 D_006ADFF0[2][4];
extern const u16 D_006ADFF8[4];
extern const s8 D_006AE000[5];
extern const s8 D_006AE100[7];
extern const s8 D_006AE110[7];
/* code */
/* Task of the config window: builds the option grid, handles the pad, draws the texts and fades the window in and out. */
void func_00688568(Task *task)
{
    ConfigWindowWork *work = (ConfigWindowWork *)task->state;
    SubBaseWindowWork *win;
    B3d2DQuadPrim *prim;
    s32 i;
    s32 j;
    s32 k;
    s32 value;

    if (work->unk19 != 0) {
        work->unk24 = BaseWindowOpen(0x6D);
        win = (SubBaseWindowWork *)work->unk24->state;
        win->visible = 1;
        win->bright = 100;
        win->x = 8;
        win->y = 0x48;
        win->w = 0x1F0;
        win->h = 0x15D;
        win->alpha = 0;
        win->noTitle = 0;
        win->camera = work->mode;
        win->primBase = 0x5A9;
        win->cursorOn = 0;
        win->scrollOn = 0;
        win->layer = work->unk20 + 1;

        work->saved[0] = SUB_CONFIG_SAVE->unk2573;
        for (i = 1; i < 4; i++) {
            if (SUB_CONFIG_SAVE->unk2574 == i) {
                work->saved[i] = 1;
            } else if (SUB_CONFIG_SAVE->unk2575 == i) {
                work->saved[i] = 2;
            } else if (SUB_CONFIG_SAVE->unk2576 == i) {
                work->saved[i] = 3;
            } else {
                work->saved[i] = 0;
            }
        }
        work->saved[4] = SUB_CONFIG_SAVE->unk2577;
        work->saved[5] = SUB_CONFIG_SAVE->unk25AC;
        work->saved[6] = SUB_CONFIG_SAVE->unk2578;
        work->saved[7] = 0;
        for (i = 0; i < sizeof(work->values); i++) {
            work->values[i] = 0;
        }
        work->cursor = 0;
        work->values[0] = work->saved[0];

        for (i = 0; i < sizeof(work->values); i++) {
            for (j = 0; j < 5; j++) {
                s32 x;
                s32 y;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 5 + j + 0x5B5);
                prim->unk8 |= D_006ADFF8[D_006AE000[j]] | 1;
                prim->unkC = work->mode;
                prim->unk98 = -1;
                x = D_006ADF90[j].x + 7;
                y = D_006ADF90[j].y + 0x35;
                prim->x[0] = prim->x[3] = win->x + x;
                prim->x[1] = prim->x[2] = prim->x[0] + D_006ADF90[j].w;
                prim->y[0] = prim->y[1] = win->y + y + i * 30;
                prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[j].h;
                prim->unkF = 3;
                prim->unkE = work->unk20 + 1;
                prim->unkD = 1;
                for (k = 0; k < 4; k++) {
                    prim->q[k] = ourGlobals.zBufferNear;
                    prim->colors[k] = D_006ADFB8[D_006ADFD8[j][k]];
                }
                B3D_Link2DDrawPrim(i * 5 + j + 0x5B5);
            }
        }

        for (i = 0; i < 2; i++) {
            s32 x;
            s32 y;

            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x5E2);
            prim->unk8 |= D_006ADFF8[0];
            prim->unkC = work->mode;
            prim->unk98 = -1;
            x = D_006ADF90[i].x + 7;
            y = D_006ADF90[i].y + 0x35;
            prim->x[0] = prim->x[3] = win->x + x;
            prim->x[1] = prim->x[2] = prim->x[0] + D_006ADF90[i].w;
            prim->y[0] = prim->y[1] = win->y + y;
            prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[i].h;
            prim->unkF = 3;
            prim->unkE = work->unk20 + 2;
            prim->unkD = 3;
            for (j = 0; j < 4; j++) {
                prim->q[j] = ourGlobals.zBufferNear;
                prim->colors[j] = D_006ADFB8[D_006ADFF0[i][j]];
            }
            B3D_Link2DDrawPrim(i + 0x5E2);
        }
        work->blinkDir[1] = 1;
        work->blink[0] = 75;
        work->blink[1] = 25;
        work->blinkDir[0] = 0;
        work->unk19 = 0;
    } else {
        win = (SubBaseWindowWork *)work->unk24->state;
    }

    if (work->unk1A != 0) {
        if (sys_padTrig[0] & 0x4000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == 8) {
                work->cursor = 0;
            } else {
                work->cursor++;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padRepeat[0] & 0x4000) {
            if (work->cursor != 8) {
                SNDDRV_StartSound(0xFC);
                work->cursor++;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padTrig[0] & 0x1000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == 0) {
                work->cursor = 8;
            } else {
                work->cursor--;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padRepeat[0] & 0x1000) {
            if (work->cursor != 0) {
                SNDDRV_StartSound(0xFC);
                work->cursor--;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padTrig[0] & 0x8000) {
            if (work->cursor < 7) {
                SNDDRV_StartSound(0xFC);
                if (work->values[work->cursor] == 0) {
                    work->values[work->cursor] = D_006AE100[work->cursor] - 1;
                } else {
                    work->values[work->cursor]--;
                }
            }
        } else if (sys_padRepeat[0] & 0x8000) {
            if (work->cursor < 7) {
                if (work->values[work->cursor] != 0) {
                    SNDDRV_StartSound(0xFC);
                    work->values[work->cursor]--;
                }
            }
        } else if (sys_padTrig[0] & 0x2000) {
            if (work->cursor < 7) {
                SNDDRV_StartSound(0xFC);
                if (work->values[work->cursor] == D_006AE100[work->cursor] - 1) {
                    work->values[work->cursor] = 0;
                } else {
                    work->values[work->cursor]++;
                }
            }
        } else if (sys_padRepeat[0] & 0x2000) {
            if (work->cursor < 7) {
                if (work->values[work->cursor] != D_006AE100[work->cursor] - 1) {
                    SNDDRV_StartSound(0xFC);
                    work->values[work->cursor]++;
                }
            }
        } else if (sys_padTrig[0] & 0x40) {
            if (work->cursor == 7) {
                SNDDRV_StartSound(0xFD);
                for (i = 0; i < 7; i++) {
                    work->saved[i] = D_006AE110[i];
                }
                DISC_SetChannel(D_006AE110[6]);
            } else if (work->cursor == 8) {
                SNDDRV_StartSound(0xFD);
                work->unk1A = 0;
                work->unk1B = 2;
            } else {
                if (work->cursor >= 1 && work->cursor <= 3) {
                    for (i = 1; i < 4; i++) {
                        if (work->cursor != i && work->saved[i] == work->values[work->cursor] && work->saved[i] != 0) {
                            work->saved[i] = work->saved[work->cursor];
                        }
                    }
                } else if (work->cursor == 6) {
                    DISC_SetChannel(work->values[6]);
                }
                if (work->saved[work->cursor] == work->values[work->cursor]) {
                    SNDDRV_StartSound(0xFF);
                } else {
                    SNDDRV_StartSound(0xFD);
                }
                work->saved[work->cursor] = work->values[work->cursor];
            }
        } else if (sys_padTrig[0] & 0x20) {
            SNDDRV_StartSound(0xFE);
            work->unk1A = 0;
            work->unk1B = 2;
        }

        for (i = 0; i < 2; i++) {
            if (work->blinkDir[i] != 0) {
                value = work->blink[i];
                value += B3D_GetVSyncInterval();
                if (value < 100) {
                    work->blink[i] = value;
                } else {
                    work->blink[i] = 100;
                    work->blinkDir[i] = 0;
                }
            } else {
                value = work->blink[i];
                value -= B3D_GetVSyncInterval();
                if (value <= 0) {
                    work->blink[i] = 0;
                    work->blinkDir[i] = 1;
                } else {
                    work->blink[i] = value;
                }
            }
        }

        {
            s32 y;

            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x5E2);
            y = D_006ADF90[0].y + 0x35;
            prim->y[0] = prim->y[1] = win->y + y + work->cursor * 30;
            prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[0].h;
            prim->unk8 |= 1;
            for (i = 0; i < 4; i++) {
                prim->colors[i].r = D_006ADFB8[D_006ADFF0[0][i]].r * work->blink[0] / 100;
                prim->colors[i].g = D_006ADFB8[D_006ADFF0[0][i]].g * work->blink[0] / 100;
                prim->colors[i].b = D_006ADFB8[D_006ADFF0[0][i]].b * work->blink[0] / 100;
                prim->colors[i].a = D_006ADFB8[D_006ADFF0[0][i]].a;
            }
        }

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x5E3);
        if (work->cursor >= 7) {
            prim->unk8 &= ~1;
        } else {
            s32 x;
            s32 y;

            x = D_006ADF90[work->values[work->cursor] + 1].x + 7;
            prim->x[0] = prim->x[3] = win->x + x;
            prim->x[1] = prim->x[2] = prim->x[0] + D_006ADF90[work->values[work->cursor] + 1].w;
            y = D_006ADF90[work->values[work->cursor] + 1].y + 0x35;
            prim->y[0] = prim->y[1] = win->y + y + work->cursor * 30;
            prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[work->values[work->cursor] + 1].h;
            for (i = 0; i < 4; i++) {
                prim->colors[i].r = D_006ADFB8[D_006ADFF0[1][i]].r * work->blink[1] / 100;
                prim->colors[i].g = D_006ADFB8[D_006ADFF0[1][i]].g * work->blink[1] / 100;
                prim->colors[i].b = D_006ADFB8[D_006ADFF0[1][i]].b * work->blink[1] / 100;
                prim->colors[i].a = D_006ADFB8[D_006ADFF0[1][i]].a;
            }
            prim->unk8 |= 1;
        }
    } else {
        for (i = 0; i < 2; i++) {
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x5E2);
            prim->unk8 &= ~1;
        }
    }

    FSF_SetDispArea(win->x, win->y, 0x1F0, 0x15D, 0);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SetColor(win->bright * 255 / 100, win->bright * 255 / 100, win->bright * 255 / 100, 0xFF);
    FSF_SetCanning(-1);
    FSF_ChangeCamera(work->mode);
    FSF_SetPriority(work->unk20 + 3);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 30.0f, 9.0f);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, work->unk14 * 255 / 100);
    FSF_Print("Config");
    for (i = 0; i < 9; i++) {
        FSF_MoveFocus(1, 8.0f, i * 30 + 0x38);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, work->unk14 * 255 / 100);
        FSF_Print("%s", D_006A6BD0[i][0]);
        for (j = 1; j < 5; j++) {
            ((u8 (*)(s16, u16, u8))FSF_SetRegion)(D_006ADF90[j].x + 7, D_006ADF90[j].w, 2);
            if (work->saved[i] == j - 1) {
                FSF_SetFontColor(0xFF, 0xFF, 0xFF, work->unk14 * 255 / 100);
            } else {
                FSF_SetFontColor(0x8E, 0x8E, 0x8E, work->unk14 * 255 / 100);
            }
            FSF_PrintRegion("%s", D_006A6BD0[i][j]);
        }
    }

    if (work->unk1B == 1) {
        win->alpha += 20;
        work->unk14 += 20;
        if (work->unk14 >= 100) {
            work->unk14 = 100;
            win->alpha = 100;
            work->unk1A = 1;
            work->unk1B = 0;
        }
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 5; j++) {
                s32 id = j + 0x5B5;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 5 + id);
                for (k = 0; k < 4; k++) {
                    prim->colors[k].a = D_006ADFB8[D_006ADFD8[j][k]].a * work->unk14 / 100;
                }
            }
        }
    } else if (work->unk1B == 2) {
        win->alpha -= 20;
        work->unk14 -= 20;
        if (work->unk14 <= 0) {
            for (i = 0x5B5; i < 0x5E4; i++) {
                B3D_UnLink2DDrawPrim(i);
            }
            win->kill = 1;
            D_006A6C84 = 0;
            SUB_CONFIG_SAVE->unk2573 = work->saved[0];
            SUB_CONFIG_SAVE->unk2577 = work->saved[4];
            SUB_CONFIG_SAVE->unk25AC = work->saved[5];
            SUB_CONFIG_SAVE->unk2578 = work->saved[6];
            SUB_CONFIG_SAVE->unk2574 = 0;
            SUB_CONFIG_SAVE->unk2575 = 0;
            SUB_CONFIG_SAVE->unk2576 = 0;
            for (i = 1; i < 4; i++) {
                if (work->saved[i] == 1) {
                    SUB_CONFIG_SAVE->unk2574 = i;
                } else if (work->saved[i] == 2) {
                    SUB_CONFIG_SAVE->unk2575 = i;
                } else if (work->saved[i] == 3) {
                    SUB_CONFIG_SAVE->unk2576 = i;
                }
            }
            SYS_DelTask(task);
        } else {
            for (i = 0; i < 8; i++) {
                for (j = 0; j < 5; j++) {
                    s32 id = j + 0x5B5;

                    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 5 + id);
                    for (k = 0; k < 4; k++) {
                        prim->colors[k].a = D_006ADFB8[D_006ADFD8[j][k]].a * work->unk14 / 100;
                    }
                }
            }
        }
    }
}
