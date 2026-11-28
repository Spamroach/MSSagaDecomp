#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct CmdPanelWork { u8 state; s8 unk1; s8 unk2; s8 selCmd; s8 cmdChk[7]; u8 padB; s16 unkC[7]; u8 pad1A[2]; s32 unk1C; s32 result; s32 camera; } CmdPanelWork;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern void SUBGAMEN_CmdPanelReset(void);
extern u8 D_006C3AC1;
extern u8 D_006A7888[];
extern u8 D_006A7898[];
extern u8 D_006A7928[];
extern u8 D_006A79F0[];
extern char *D_006A7A00[];
/* code */
/* Command panel task: moves the cursor, handles decide/cancel, slides the command plates in and draws the panel, the command names and the blinking cursor. */
void func_0068CB08(Task *task)
{
    WinDrawInitParam init;
    WinDrawParam param;
    s16 slideX[8] = { -104, -76, -53, -33, -19, -8, -2, 0 };
    CmdPanelWork *work;
    s32 alpha;
    s32 i;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    f32 x;
    f32 xr;
    u8 *color;

    work = (CmdPanelWork *)task->state;
    switch (work->state) {
    case 0:
        init.unk0 = work->camera;
        init.unk4 = 0x2E9;
        init.unk8 = 0x6B;
        init.unkC = 0x101;
        init.unk10 = 0xF;
        init.unk14 = D_006A79F0;
        init.unk18 = (s32)D_006A7888;
        init.unk1C = D_006A7898;
        init.unk20 = 0;
        init.unk24 = 0;
        init.unk28 = (s32)D_006A7928;
        WIN_DrawInit(&init);
        work->state = 1;
        break;
    case 1:
        if (work->unk1C != 0) {
            work->state = 2;
        }
        if (sys_padRepeat[0] & 0x1000) {
            if (work->selCmd != 0 || (sys_padTrig[0] & 0x1000)) {
                work->selCmd = (work->selCmd + D_006C3AC1 - 1) % D_006C3AC1;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            if (work->selCmd != D_006C3AC1 - 1 || (sys_padTrig[0] & 0x4000)) {
                work->selCmd = (work->selCmd + 1) % D_006C3AC1;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 0x20) {
            work->state = work->result = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->cmdChk[work->selCmd] == 0) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_CmdPanelReset();
        return;
    }
    if (work->unk1C == 1) {
        if (work->unk1 > 0) {
            work->unk1--;
        }
        work->unk2 = 0x20;
    } else {
        if (work->unk1 < 4) {
            work->unk1++;
        }
        work->unk2 = (work->unk2 + 1) % 64;
    }
    alpha = work->unk1 * 0x7F / 4 + 0x80;
    param.unk0 = 0x2E9;
    param.unk4 = (D_006C3AC1 == 7) ? 0xF : 0xD;
    param.unk8 = 8;
    param.unkC = 0x3E;
    param.unk10 = 0x6B;
    param.unk14 = 0x101;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x8A;
    param.unk24 = D_006A7898;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = (s32)D_006A7928;
    param.unk38 = D_006A79F0;
    param.unk34 = (s32)D_006A7888;
    WIN_Draw(&param);
    for (i = 0; i < D_006C3AC1; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x2EA);
        prim->unk32 = -(slideX[work->unkC[i]] + -0x32);
        quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(i + 0x2F0);
        x = slideX[work->unkC[i]] + 8;
        xr = x + 104.0f;
        quad->x[0] = x;
        quad->x[3] = x;
        quad->x[1] = xr;
        quad->x[2] = xr;
    }
    FSF_SetDispArea(8, 0x3E, 0x6B, 0x101, 0);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x8C);
    FSF_SetFont(0);
    FSF_FlagOn(0x400);
    FSF_ChangeCamera(work->camera);
    for (i = 0; i < D_006C3AC1; i++) {
        if (work->cmdChk[i] == 0) {
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        } else {
            FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
        }
        FSF_MoveFocus(1, slideX[work->unkC[i]] + 8, i * 0x20 + 1);
        FSF_Print("%s", D_006A7A00[i]);
    }
    FSF_FlagOff(0x400);
    FSF_ChangeCamera(work->camera);
    prim = B3D_Get2DDrawPrim(0x2E9);
    color = D_006A7898;
    if (work->unk2 < 0x20) {
        prim->color.r = color[0] * work->unk2 / 32 * alpha / 255;
        prim->color.g = color[1] * work->unk2 / 32 * alpha / 255;
        prim->color.b = color[2] * work->unk2 / 32 * alpha / 255;
    } else {
        prim->color.r = color[0] * (0x40 - work->unk2) / 32 * alpha / 255;
        prim->color.g = color[1] * (0x40 - work->unk2) / 32 * alpha / 255;
        prim->color.b = color[2] * (0x40 - work->unk2) / 32 * alpha / 255;
    }
    prim->unk32 = -(slideX[work->unkC[work->selCmd]] + -0x35);
    prim->unk34 = -(work->selCmd * 0x20 + -0x80);
    for (i = 0; i < D_006C3AC1; i++) {
        if (work->unkC[i] < 7) {
            work->unkC[i]++;
        }
    }
}
