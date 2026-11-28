#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern u8 D_006A7AE8[];
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
extern void WIN_DrawCursor1(WinCursorParam *param);
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
extern void SUBGAMEN_ItemSortWinReset(void);
extern void SUBGAMEN_ItemSortWinSort(s32 mode);
extern void func_0068E138(void);
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
extern s32 WIN_PadNyuryoku1(WinPadWork *pad);
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void WIN_NormalDraw(WinNormalParam *param);
extern char *D_006A7B10[];
extern WinNormalParam D_006C3F38;
extern u8 D_006A7B08[];
/* code */
/* Task of the item sort window: handles the menu input, fades the window in/out and draws the nine sort modes. */
void func_0068E248(Task *task)
{
    WinCursorParam cursor;
    WinDrawParam param;
    ItemSortWinWork *work;
    s32 ret;
    s32 alpha;
    s32 prevCamera;
    s32 i;
    s32 y;

    work = (ItemSortWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_0068E138();
        work->state = 1;
        break;
    case 1:
        ret = WIN_PadNyuryoku1(&work->pad);
        if (ret == 2) {
            work->result = 2;
            work->state = 2;
            SNDDRV_StartSound(0xFE);
        } else if (ret == 1) {
            work->result = 1;
            work->state = 2;
            SUBGAMEN_ItemSortWinSort(work->pad.cursor);
            SNDDRV_StartSound(0xFD);
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_ItemSortWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_006C3F38.unk18 = alpha;
    WIN_NormalDraw(&D_006C3F38);
    param.unk0 = 0x53F;
    param.unk4 = 1;
    param.unk8 = 0xE;
    param.unkC = 0x3E;
    param.unk10 = 0xED;
    param.unk14 = 0xE9;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x9E;
    param.unk24 = 0;
    param.unk28 = (s32)D_006A7AE8;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A7B08;
    WIN_Draw(&param);
    cursor.prim = 0x53F;
    cursor.x = 0xE;
    cursor.y = 0x3E;
    cursor.w = 0xED;
    cursor.h = 0xE9;
    cursor.alpha = alpha;
    cursor.cursor = work->pad.cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->cursorAnim;
    cursor.unk24 = D_006A7AE8;
    WIN_DrawCursor1(&cursor);
    FSF_SetDispArea(0xE, 0x3E, 0xED, 0xE9, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xA0);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->camera);
    y = 0xD;
    for (i = 0; i < 9; i++) {
        FSF_MoveFocus(1, 19.0f, y);
        FSF_Print("%s", D_006A7B10[i]);
        y += 0x18;
    }
    FSF_ChangeCamera(prevCamera);
}
