#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct KakuninWinWork { u8 state; u8 type; u8 pad2[2]; s32 msg[9]; s32 unk28; s32 choice[3]; s32 width; s32 choiceCount; s32 result; s32 unk44; } KakuninWinWork;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
extern WinNormalParam D_00543A48;
extern u16 D_0052ED38[];
extern u8 D_0052ED58[];
extern char *D_0052ED60[8];
extern void WIN_NormalDraw(WinNormalParam *param);
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_DrawCursor1(WinCursorParam *param);
extern void SUBGAMEN_KakuninWinReset(void);
extern char *strncpy(char *dst, const char *src, u32 n);
/* code */
/* Confirmation window task: moves the cursor, handles decide/cancel and draws the message (with inserted names) and the choices. */
void func_0051D3A8(Task *task)
{
    WinCursorParam cursorParam;
    WinDrawParam drawParam;
    char text[0x200];
    s32 tagLen;
    s32 oldCamera;
    KakuninWinWork *work = (KakuninWinWork *)task->state;
    char *src;
    s32 argNo;
    s32 pos;
    s32 found;
    s32 i;
    s32 nameLen;

    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (work->choiceCount >= 2) {
            if (sys_padRepeat[0] & 0x1000) {
                if (work->type != 0 || (sys_padTrig[0] & 0x1000)) {
                    work->type = (work->type + work->choiceCount - 1) % work->choiceCount;
                    SNDDRV_StartSound(0xFC);
                }
            } else if (sys_padRepeat[0] & 0x4000) {
                if (work->type != work->choiceCount - 1 || (sys_padTrig[0] & 0x4000)) {
                    work->type = (work->type + 1) % work->choiceCount;
                    SNDDRV_StartSound(0xFC);
                }
            }
            if (sys_padTrig[0] & 0x20) {
                work->state = work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        } else {
            if (sys_padTrig[0] & 0x20) {
                work->state = work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 2:
        break;
    }
    WIN_NormalDraw(&D_00543A48);
    if (work->choiceCount >= 2) {
        drawParam.unk0 = 0x26C;
        drawParam.unk4 = 1;
        drawParam.unk8 = 0x70;
        drawParam.unkC = 0x59;
        drawParam.unk10 = 0x120;
        drawParam.unk14 = 0xC3;
        drawParam.unk18 = 0xFF;
        drawParam.unk1C = 0xFF;
        drawParam.unk20 = 0xB2;
        drawParam.unk24 = NULL;
        drawParam.unk28 = (s32)D_0052ED38;
        drawParam.unk2C = 0;
        drawParam.unk30 = 0;
        drawParam.unk34 = 0;
        drawParam.unk38 = D_0052ED58;
        WIN_Draw(&drawParam);
        cursorParam.prim = 0x26C;
        cursorParam.x = 0x70;
        cursorParam.y = 0x59;
        cursorParam.w = 0x120;
        cursorParam.h = 0xC3;
        cursorParam.alpha = 0xFF;
        cursorParam.cursor = work->type;
        cursorParam.lineHeight = 0x18;
        cursorParam.anim = 0x20;
        cursorParam.unk24 = (u8 *)D_0052ED38;
        WIN_DrawCursor1(&cursorParam);
    }
    if (work->state == 4) {
        SUBGAMEN_KakuninWinReset();
        return;
    }
    FSF_SetDispArea(0x70, 0x59, 0x120, 0xC3, 0xF);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xB4);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    oldCamera = FSF_ChangeCamera(work->unk44);
    pos = 0;
    src = (char *)work->unk28;
    argNo = 0;
    while (*src != 0) {
        found = 0;
        for (i = 0; i < 8; i++) {
            tagLen = strlen(D_0052ED60[i]);
            if (strncmp(src, D_0052ED60[i], tagLen) == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            if (i == 6) {
                if (work->msg[argNo] >= 0) {
                    nameLen = strlen((char *)(0x01FDEDA8 + work->msg[argNo] * 0x7C));
                    strncpy(text + pos, (char *)(0x01FDEDA8 + work->msg[argNo] * 0x7C), nameLen);
                } else {
                    nameLen = strlen((char *)(0x01FDDB90 + -work->msg[argNo] * 0x48));
                    strncpy(text + pos, (char *)(0x01FDDB90 + -work->msg[argNo] * 0x48), nameLen);
                }
            } else if (i == 7) {
                nameLen = strlen((char *)(0x01FDE880 + work->msg[argNo] * 0x78));
                strncpy(text + pos, (char *)(0x01FDE880 + work->msg[argNo] * 0x78), nameLen);
            } else {
                nameLen = strlen((char *)(0x01FDF2FC + work->msg[argNo] * 0x28));
                strncpy(text + pos, (char *)(0x01FDF2FC + work->msg[argNo] * 0x28), nameLen);
            }
            pos += nameLen;
            argNo++;
            src += tagLen;
        } else {
            text[pos++] = *src++;
        }
    }
    text[pos] = 0;
    FSF_MoveFocus(1, 15.0f, 19.0f);
    FSF_Print("%s", text);
    FSF_ChangeCamera(oldCamera);
    FSF_SetDispArea(0x70, 0x59, 0x120, 0xC3, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xB4);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    oldCamera = FSF_ChangeCamera(work->unk44);
    for (i = 0; i < work->choiceCount; i++) {
        FSF_MoveFocus(1, 15.0f, work->width + 2 + i * 0x18);
        FSF_Print("%s", (char *)work->choice[i]);
    }
    FSF_ChangeCamera(oldCamera);
}
