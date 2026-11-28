#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlKakuninWork { s32 state; s32 stat; s32 padOn; s32 unkC; } SlKakuninWork;
/* code */
/* Task of the "save your progress?" confirmation: builds its bars, lines and cursor, moves the cursor and reports Yes/No. */
void func_00523C60(Task *task)
{
    B3dRGBA cursorColors[4] = { { 0x00, 0x21, 0x98, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x00, 0x21, 0x98, 0xFF } };
    f32 leftAlpha[4] = { 0.0f, 128.0f, 128.0f, 0.0f };
    f32 rightAlpha[4] = { 128.0f, 0.0f, 0.0f, 128.0f };
    SlKakuninWork *work = (SlKakuninWork *)task->state;
    B3d2DQuadPrim *quad;
    s32 i;
    s32 j;
    s16 lineSpace;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            B3d2DDrawPrim *bar = B3D_Get2DDrawPrim(i + 0x6BF);

            bar->unk8 = 0xF81;
            bar->unkC = 3;
            bar->unkD = 1;
            bar->unkE = 1;
            bar->unkF = 3;
            bar->color.r = 5;
            bar->color.g = 5;
            bar->color.b = 5;
            bar->color.a = 0xFF;
            bar->unk28 = -1;
            bar->unk2A = 0;
            bar->unk2C = 0;
            bar->unk2E = 0x200;
            bar->unk30 = 0xE0;
            bar->unk32 = 0;
            bar->unk34 = 0;
            bar->unk38 = 1.0f;
            bar->unk3C = 0;
            bar->x = 0.0f;
            bar->y = i * 0xE0;
            bar->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x6BF);
        }

        for (i = 0; i < 2; i++) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C1);
            quad->unk8 = 0x4F85;
            quad->unkC = 3;
            quad->unkD = 1;
            quad->unkE = 2;
            quad->unkF = 3;
            for (j = 0; j < 4; j++) {
                quad->colors[j].r = 0;
                quad->colors[j].g = 0x5C;
                quad->colors[j].b = 0xCD;
                quad->colors[j].a = leftAlpha[j];
            }
            quad->x[0] = 0.0f;
            quad->x[1] = 256.0f;
            quad->x[2] = quad->x[1];
            quad->x[3] = quad->x[0];
            quad->y[0] = i * 0xA0 + 0x6A;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 2.0f;
            quad->y[3] = quad->y[2];
            quad->q[0] = 0.0f;
            quad->q[1] = 0.0f;
            quad->q[2] = 0.0f;
            quad->q[3] = 0.0f;
            quad->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C1);

            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C3);
            quad->unk8 = 0x4F85;
            quad->unkC = 3;
            quad->unkD = 1;
            quad->unkE = 2;
            quad->unkF = 3;
            for (j = 0; j < 4; j++) {
                quad->colors[j].r = 0;
                quad->colors[j].g = 0x5C;
                quad->colors[j].b = 0xCD;
                quad->colors[j].a = rightAlpha[j];
            }
            quad->x[0] = 256.0f;
            quad->x[1] = 512.0f;
            quad->x[2] = quad->x[1];
            quad->x[3] = quad->x[0];
            quad->y[0] = i * 0xA0 + 0x6A;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 2.0f;
            quad->y[3] = quad->y[2];
            quad->q[0] = 0.0f;
            quad->q[1] = 0.0f;
            quad->q[2] = 0.0f;
            quad->q[3] = 0.0f;
            quad->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C3);
        }

        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
        quad->unk8 = 0x4F84;
        quad->unkC = 3;
        quad->unkD = 2;
        quad->unkE = 10;
        quad->unkF = 3;
        for (i = 0; i < 4; i++) {
            quad->colors[i].r = cursorColors[i].r;
            quad->colors[i].g = cursorColors[i].g;
            quad->colors[i].b = cursorColors[i].b;
            quad->colors[i].a = cursorColors[i].a;
        }
        quad->x[0] = 100.0f;
        quad->x[1] = 180.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
        quad->y[0] = work->unkC * 24 + 200;
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 24.0f;
        quad->y[3] = quad->y[2];
        quad->q[0] = 0.0f;
        quad->q[1] = 0.0f;
        quad->q[2] = 0.0f;
        quad->q[3] = 0.0f;
        quad->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C5);
        work->state = 1;
        break;
    case 1:
        if (work->padOn == 1) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
            quad->unk8 |= 1;
            work->state = 2;
        }
        break;
    case 2:
        if (sys_padRepeat[0] & 0x5000) {
            work->unkC = (work->unkC + 1) & 1;
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
            quad->y[0] = work->unkC * 24 + 200;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 24.0f;
            quad->y[3] = quad->y[2];
            SNDDRV_StartSound(0xFC);
        }
        if (sys_padTrig[0] & 0x20) {
            work->stat = 2;
            work->state = 3;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->unkC == 0) {
                work->stat = 1;
                SNDDRV_StartSound(0xFD);
            } else {
                work->stat = 2;
                SNDDRV_StartSound(0xFE);
            }
            work->state = 3;
        }
        break;
    }

    FSF_SetFont(0);
    FSF_SetDispArea(100, 132, 512, 448, 0);
    FSF_SetPriority(5);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_MoveFocus(1, 0.0f, 0.0f);
    lineSpace = FSF_SetLineSpace(24);
    FSF_Print("Do you want to save your game progress?\n\n\n  Yes\n  No");
    FSF_SetLineSpace(lineSpace);
}
