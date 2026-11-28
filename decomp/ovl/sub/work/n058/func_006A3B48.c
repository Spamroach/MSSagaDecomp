#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ZukanListWinWork { u8 state; s8 fade; s8 unk2; s8 unk3; WinPadWork pad; s32 unk10; s32 result; s32 camera; } ZukanListWinWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
typedef struct ZukanEnemyEntry { char *name; u16 id; u16 unk6; } ZukanEnemyEntry;
typedef struct ZukanListMarkParam { u8 *unk0; s32 prim; s32 unk8; s32 unkC; s32 priority; s32 color; s32 alpha; f32 scale; } ZukanListMarkParam;
extern void WIN_TitleScrollDraw(WinNormalParam *param);
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_DrawCursor2(WinCursorParam *param);
extern s32 WIN_PadNyuryoku2(WinPadWork *pad);
extern u16 FSF_SetPriority(u16 priority);
extern void func_006A3A08(void);
extern Task *D_006C6C30;
extern WinNormalParam D_006C6C38;
extern ZukanEnemyEntry D_006ACD00[];
extern s8 D_006C6858[];
extern s8 D_006C6C88[];
extern u8 D_006AD688[];
extern u8 D_006AD6A8[][0x10];
extern u8 D_006AD848[];
/* code */
/* Task of the enemy list window of the encyclopedia: handles the pad, fades and draws the list of enemy names (unknown ones as a dash line), the frame and the cursor. */
void func_006A3B48(Task *task)
{
    ZukanListMarkParam mark;
    WinCursorParam cursorParam;
    WinDrawParam param;
    ZukanListWinWork *work;
    s32 result;
    s32 color;
    s32 row;
    s32 oldCamera;
    s32 i;
    s32 last;
    s32 top;
    s32 beforeTop;
    s32 column;
    s32 prim;
    s32 n;
    s32 id;
    s32 flag;

    work = (ZukanListWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_006A3A08();
        work->state = 1;
        break;
    case 1:
        result = WIN_PadNyuryoku2(&work->pad);
        if (result == 1) {
            id = D_006ACD00[work->pad.unk6 + work->pad.cursor].id;
            if (id < 0x100) {
                flag = 0x67;
            } else {
                id -= 0x100;
                flag = 0x68;
            }
            if (EvtGetHairetsu(flag, id) != 0) {
                work->result = result;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (result == 2) {
            work->state = 2;
            work->result = result;
            SNDDRV_StartSound(0xFE);
        }
        break;
    case 2:
        break;
    case 5:
        for (prim = 0x41B; prim < 0x441; prim++) {
            B3D_UnLink2DDrawPrim(prim);
        }
        SYS_DelTask(D_006C6C30);
        D_006C6C30 = NULL;
        return;
    }
    if (work->unk2 == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->unk3 = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->unk3 = (work->unk3 + 1) % 64;
    }
    color = work->fade * 0x7F / 4 + 0x80;
    FSF_SetDispArea(8, 0x38, 0x1F0, 0x178, 0);
    FSF_SetFont(1);
    prim = 0x427;
    row = 0;
    FSF_SetCanning(-1);
    FSF_SetPriority(0x98);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(color, color, color, 0xFF);
    FSF_MoveFocus(1, 30.0f, 9.0f);
    FSF_SetFontColor(color * 0x5E / 255, color * 0xD9 / 255, color * 0x92 / 255, 0xFF);
    FSF_MoveFocus(1, 239.0f, 9.0f);
    FSF_SetFontColor(color, color, color, 0xFF);
    FSF_MoveFocus(1, 255.0f, 9.0f);
    top = work->pad.unk6;
    beforeTop = top - 1;
    last = beforeTop + work->pad.unk0 * 2;
    mark.scale = 1.0f;
    mark.alpha = 0xFF;
    mark.unk8 = 0x100;
    mark.unkC = 0xF4;
    mark.priority = 0x95;
    mark.color = color;
    for (i = top, n = 0; i <= last; i++) {
        if (D_006C6858[i] == 0) {
            mark.color = color;
        } else {
            mark.color = color / 2;
        }
        mark.unk0 = D_006AD6A8[n];
        n++;
        mark.prim = prim;
        if (D_006C6C88[i] != 0) {
            FSF_SetFontColor(mark.color, mark.color, mark.color, 0xFF);
            column = i & 1;
            FSF_MoveFocus(1, column ? 249.0f : 9.0f, row * 0x18 + 0x2A);
            FSF_Print("%s", D_006ACD00[i].name);
        } else {
            FSF_SetFontColor(mark.color / 2, mark.color / 2, mark.color / 2, 0xFF);
            column = i & 1;
            FSF_MoveFocus(1, column ? 249.0f : 9.0f, row * 0x18 + 0x2A);
            /* "―――――――――――――――" */
            FSF_Print("\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174");
        }
        row += column;
    }
    FSF_ChangeCamera(oldCamera);
    D_006C6C38.unk34 = work->pad.unk6 / 2;
    D_006C6C38.unk18 = color;
    WIN_TitleScrollDraw(&D_006C6C38);
    param.unk0 = 0x426;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x38;
    param.unk10 = 0x1F0;
    param.unk14 = 0x178;
    param.unk18 = color;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006AD848;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006AD688;
    WIN_Draw(&param);
    cursorParam.prim = 0x426;
    cursorParam.x = 8;
    cursorParam.y = 0x38;
    cursorParam.w = 0x1F0;
    cursorParam.h = 0x178;
    cursorParam.alpha = color;
    cursorParam.cursor = work->pad.cursor;
    cursorParam.lineHeight = 0x18;
    cursorParam.anim = work->unk3;
    cursorParam.unk24 = D_006AD848;
    WIN_DrawCursor2(&cursorParam);
}
