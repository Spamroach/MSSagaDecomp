#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 pad23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
typedef struct SlListRect { f32 x; f32 y; f32 w; f32 h; } SlListRect;
extern WinNormalParam D_00545A48[];
extern SlFileHead D_00545100[];
extern u8 D_005458F1;
extern u8 D_00545B88[5][0x48];
extern u8 D_00545CF0[5][0x1E];
extern B3dRGBA D_0052FEA8[4];
extern B3dRGBA D_0052FEB8[4][4];
extern SlListRect D_0052FE68[4];
extern char D_003B77E8[][0x18];
extern char D_003B7B90[][0x18];
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern void WIN_NormalDraw(WinNormalParam *param);
extern void WIN_NormalDispON_OFF(WinNormalParam *param, s32 on);
/* code */
/* Prints the visible rows of the save-file list: number, state or name, unit, play time and place. */
#define SL_FILE_LIST_DRAW_ROWS() \
    for (i = 0; i < 5; i++) { \
        prim = B3D_Get2DDrawPrim(i + 0x70D); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x712); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x713); \
        prim->unk8 &= ~1; \
        if (i >= D_005458F1) { \
            break; \
        } \
        if ((work->top + i + 1) / 10 != 0) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 27.0f, i * 0x40 + 0x54); \
            FSF_Print("\x82\x50"); \
        } \
        FSF_SetFont(0); \
        FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
        FSF_FlagOn(0x8000); \
        FSF_SetPriority(5); \
        FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
        FSF_MoveFocus(1, 47.0f, i * 0x40 + 0x54); \
        FSF_Print("%d", (work->top + i + 1) % 10); \
        FSF_FlagOff(0x8000); \
        head = &D_00545100[work->top + i]; \
        if (head->unk0 == 0xFF) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 196.0f, i * 0x40 + 0x60); \
            FSF_Print("Corrupt data"); \
        } else if (head->unk0 == 0xFE) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_MoveFocus(1, 196.0f, i * 0x40 + 0x60); \
            if (work->mode == 0) { \
                FSF_SetFontColor(work->unk18 / 2, work->unk18 / 2, work->unk18 / 2, 0xFF); \
                FSF_Print("Unused file"); \
            } else { \
                FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
                FSF_Print("New data"); \
            } \
        } else { \
            prim = B3D_Get2DDrawPrim(i + 0x70D); \
            prim->unk8 |= 1; \
            if (head->unk0 / 10 != 0) { \
                prim = B3D_Get2DDrawPrim(i * 2 + 0x712); \
                prim->unk8 |= 1; \
                prim->unk2A = head->unk0 / 10 % 6 * 10; \
                if (head->unk0 / 10 < 6) { \
                    prim->unk2C = 0; \
                } else { \
                    prim->unk2C = 0x11; \
                } \
            } \
            prim = B3D_Get2DDrawPrim(i * 2 + 0x713); \
            prim->unk8 |= 1; \
            prim->unk2A = head->unk0 % 10 % 6 * 10; \
            if (head->unk0 % 10 < 6) { \
                prim->unk2C = 0; \
            } else { \
                prim->unk2C = 0x11; \
            } \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 120.0f, i * 0x40 + 0x54); \
            FSF_Print("%s", head->unk1); \
            FSF_SetFont(1); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 121.0f, i * 0x40 + 0x6D); \
            FSF_Print("\x82\x6C\x82\x72\x81\x46%s", head->unkF); \
            FSF_SetFont(1); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18 * 9 / 255, work->unk18 * 200 / 255, work->unk18 * 102 / 255, 0xFF); \
            FSF_MoveFocus(1, 378.0f, i * 0x40 + 0x6D); \
            FSF_Print("TIME %2d:%02d", head->unk21, head->unk22); \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 264.0f, i * 0x40 + 0x54); \
            if (head->unk24 == 1) { \
                FSF_Print("%s", D_003B77E8[head->unk26]); \
            } else if (head->unk24 == 2) { \
                FSF_Print("%s", D_003B7B90[head->unk26]); \
            } \
        } \
    }

/* Task of the save-file list: builds its windows and prims, moves the cursor and scrolls, and prints the rows. */
void func_00521CC8(Task *task)
{
    SlFileListWork *work = (SlFileListWork *)task->state;
    B3d2DDrawPrim *prim;
    B3d2DQuadPrim *quad;
    SlFileHead *head;
    s32 i;
    s32 j;
    s32 k;
    f32 right;

    switch (work->state) {
    case 0:
        /* one window per row */
        for (i = 0; i < 5; i++) {
            D_00545A48[i].unk0 = 3;
            D_00545A48[i].unk4 = i * 5 + 0x6DA;
            D_00545A48[i].unk8 = 0x18;
            D_00545A48[i].unkC = i * 0x40 + 0x50;
            D_00545A48[i].unk10 = 0x1C0;
            D_00545A48[i].unk14 = 0x30;
            D_00545A48[i].unk18 = 0xFF;
            D_00545A48[i].unk1C = 0xFF;
            D_00545A48[i].unk20 = 3;
            D_00545A48[i].unk38 = D_00545B88[i];
            D_00545A48[i].unk3C = D_00545CF0[i];
            WIN_NormalDrawInit(&D_00545A48[i]);
            WIN_NormalDraw(&D_00545A48[i]);
        }
        for (i = 0; i < 5; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x6F3);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 1;
            prim->unkF = 3;
            prim->color.r = 5;
            prim->color.g = 5;
            prim->color.b = 5;
            prim->color.a = 0x80;
            prim->unk28 = -1;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0x200;
            prim->unk30 = 0x2E;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = 0.0f;
            prim->y = i * 0x40 + 0x58;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x6F3);
        }
        /* four gradient panels per row */
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 4; j++) {
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
                quad->unk8 = 0x4F84;
                quad->unkC = 3;
                quad->unkD = 1;
                quad->unkE = 2;
                quad->unkF = 3;
                for (k = 0; k < 4; k++) {
                    quad->colors[k].r = D_0052FEB8[j][k].r;
                    quad->colors[k].g = D_0052FEB8[j][k].g;
                    quad->colors[k].b = D_0052FEB8[j][k].b;
                    quad->colors[k].a = D_0052FEB8[j][k].a;
                }
                quad->x[0] = D_0052FE68[j].x;
                right = quad->x[0] + D_0052FE68[j].w;
                quad->x[3] = quad->x[0];
                quad->x[1] = right;
                quad->x[2] = right;
                quad->y[1] = quad->y[0] = i * 0x40 + 0x4A + D_0052FE68[j].y;
                quad->y[3] = quad->y[2] = quad->y[0] + D_0052FE68[j].h;
                quad->q[0] = 0.0f;
                quad->q[1] = 0.0f;
                quad->q[2] = 0.0f;
                quad->q[3] = 0.0f;
                quad->unk98 = -1;
                B3D_Link2DDrawPrim(i * 4 + 0x6F8 + j);
            }
        }
        /* cursor bar */
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x70C);
        quad->unk8 = 0x4F85;
        quad->unkC = 3;
        quad->unkD = 2;
        quad->unkE = 0xA;
        quad->unkF = 3;
        for (i = 0; i < 4; i++) {
            quad->colors[i].r = D_0052FEA8[i].r;
            quad->colors[i].g = D_0052FEA8[i].g;
            quad->colors[i].b = D_0052FEA8[i].b;
            quad->colors[i].a = D_0052FEA8[i].a;
        }
        quad->x[3] = quad->x[0] = 26.0f;
        quad->x[2] = quad->x[1] = 470.0f;
        quad->y[1] = quad->y[0] = work->cursor * 0x40 + 0x52;
        quad->y[3] = quad->y[2] = quad->y[0] + 44.0f;
        quad->q[0] = 0.0f;
        quad->q[1] = 0.0f;
        quad->q[2] = 0.0f;
        quad->q[3] = 0.0f;
        quad->unk98 = -1;
        B3D_Link2DDrawPrim(0x70C);
        for (i = 0; i < 5; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x70D);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 5;
            prim->unkF = 3;
            prim->color.r = 0xFF;
            prim->color.g = 0xFF;
            prim->color.b = 0xFF;
            prim->color.a = 0xFF;
            prim->unk28 = 0x42;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0x14;
            prim->unk30 = 0x11;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = 69.0f;
            prim->y = i * 0x40 + 0x54;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x70D);
        }
        for (i = 0; i < 10; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x712);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 5;
            prim->unkF = 3;
            prim->color.r = 0xFF;
            prim->color.g = 0xFF;
            prim->color.b = 0xFF;
            prim->color.a = 0xFF;
            prim->unk28 = 0x41;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0xA;
            prim->unk30 = 0x11;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = i % 2 * 10 + 0x59;
            prim->y = i / 2 * 0x40 + 0x54;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x712);
        }
        /* hide the rows that have no file */
        if (D_005458F1 < 5) {
            for (i = D_005458F1; i < 5; i++) {
                WIN_NormalDispON_OFF(&D_00545A48[i], 0);
            }
        }
        for (i = 0; i < 5 && i < D_005458F1; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x6F3);
            prim->unk8 |= 1;
            for (j = 0; j < 4; j++) {
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
                quad->unk8 |= 1;
            }
        }
        work->state = 1;
        break;
    case 1:
        if (sys_padRepeat[0] & 0x1000) {
            /* up */
            work->cursor--;
            if (work->top > 0) {
                if (work->cursor <= 0) {
                    work->cursor = 1;
                    work->top--;
                }
                SNDDRV_StartSound(0xFC);
            } else if (work->cursor < 0) {
                if (sys_padTrig[0] & 0x1000) {
                    if (D_005458F1 >= 5) {
                        work->cursor = 4;
                        work->top = D_005458F1 - 5;
                    } else {
                        work->cursor = D_005458F1 - 1;
                    }
                    if (work->cursor != 0) {
                        SNDDRV_StartSound(0xFC);
                    }
                } else {
                    work->cursor = 0;
                    work->top = 0;
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            /* down */
            work->cursor++;
            if (work->top < D_005458F1 - 5) {
                if (work->cursor >= 4) {
                    work->cursor = 3;
                    work->top++;
                }
                SNDDRV_StartSound(0xFC);
            } else if (work->cursor >= 5) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    work->top = 0;
                } else {
                    work->cursor = 4;
                    work->top = D_005458F1 - 5;
                }
                if (work->cursor != 4) {
                    SNDDRV_StartSound(0xFC);
                }
            } else if (work->cursor >= D_005458F1) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    work->top = 0;
                } else {
                    work->cursor = D_005458F1 - 1;
                }
                if (work->cursor != D_005458F1 - 1) {
                    SNDDRV_StartSound(0xFC);
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        }
        if (sys_padTrig[0] & 0x20) {
            work->result = 1;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            work->result = 0;
        } else {
            work->result = -1;
        }
        SL_FILE_LIST_DRAW_ROWS();
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x70C);
        quad->y[1] = quad->y[0] = work->cursor * 0x40 + 0x52;
        quad->y[3] = quad->y[2] = quad->y[0] + 44.0f;
        break;
    case 2:
        SL_FILE_LIST_DRAW_ROWS();
        break;
    case 3:
        work->state = 4;
        break;
    }
}
