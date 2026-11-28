#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTownWinWork { u8 state; u8 loadState; s8 fade; s8 closing; s32 cursorAnim; WinPadWork pad; s32 result; s32 readId; s32 texture; s32 camera; } SelectTownWinWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_TitleScrollDraw(WinNormalParam *param);
extern void WIN_DrawCursor1(WinCursorParam *param);
extern s32 WIN_PadNyuryoku1(WinPadWork *pad);
extern WinNormalParam D_006C5248;
extern u8 D_006C5128[];
extern u8 D_006C5138[];
extern u8 D_006A88A8[];
extern u8 D_006A88B8[];
extern u8 D_006A88C8[];
extern u8 D_006A88E8[];
extern s32 win_texHTop;
extern char glb_townName[][0x18];
extern void func_00696150(void);
extern void SUBGAMEN_SelectTownWinReset(void);
/* code */
/* Task of the town select window: handles the list input, loads the picture of the town under the cursor and draws the frame, the town list and the cursor. */
void func_00696290(Task *task)
{
    WinDrawParam param;
    WinCursorParam cursor;
    SelectTownWinWork *work;
    B3d2DDrawPrim *prim;
    s32 ret;
    u8 town;
    s32 index;
    s32 handle;
    s32 alpha;
    s32 i;
    s32 last;
    s32 prevCamera;
    s32 line;
    u8 gray;

    work = (SelectTownWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00696150();
        work->state = 1;
        break;
    case 1:
        town = D_006C5128[work->pad.unk6 + work->pad.cursor];
        ret = WIN_PadNyuryoku1(&work->pad);
        index = work->pad.unk6 + work->pad.cursor;
        if (town != D_006C5128[index]) {
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
                work->readId = -1;
            }
            if (work->texture != -1) {
                B3D_DelTexture(work->texture);
                work->texture = -1;
            }
            if (D_006C5128[work->pad.unk6 + work->pad.cursor] == 0xFF) {
                work->loadState = 2;
            } else {
                work->loadState = 0;
            }
        } else if (ret == 1) {
            if (town != 0xFF) {
                if (D_006C5138[index] != 0) {
                    work->result = 1;
                    work->state = 2;
                    SNDDRV_StartSound(0xFD);
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else if (ret == 2) {
            work->state = 2;
            work->result = 2;
            SNDDRV_StartSound(0xFE);
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectTownWinReset();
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
    switch (work->loadState) {
    case 0:
        work->readId = _DISC_RegistReadFile(D_006C5128[work->pad.unk6 + work->pad.cursor] + 0x202, 4, 0xFFFFFFFF);
        if (work->readId == -1) {
            break;
        }
        work->loadState = 1;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(D_006C5128[work->pad.unk6 + work->pad.cursor] + 0x202));
            FIFO_LockMemory(handle);
            work->texture = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x52);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->loadState = 2;
        }
        break;
    case 2:
        break;
    }
    alpha = work->fade * 127 / 4 + 0x80;
    FSF_SetDispArea(8, 0x2F, 0xF8, 0x178, 0);
    gray = alpha;
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xA1);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(gray, gray, gray, 0xFF);
    FSF_MoveFocus(1, 31.0f, 9.0f);
    FSF_Print("Select Town");
    param.unk0 = 0x58D;
    param.unk4 = 2;
    param.unk8 = 8;
    param.unkC = 0x2F;
    param.unk10 = 0xF8;
    param.unk14 = 0x178;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x9E;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006A88C8;
    param.unk2C = (s32)D_006A88B8;
    param.unk30 = 0;
    param.unk38 = D_006A88E8;
    param.unk34 = (s32)D_006A88A8;
    WIN_Draw(&param);
    last = work->pad.unk6 + work->pad.unk0 - 1;
    line = 0;
    for (i = work->pad.unk6; i <= last && D_006C5128[i] != 0xFF; i++) {
        if (D_006C5138[i] != 0) {
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        } else {
            FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
        }
        FSF_MoveFocus(1, 31.0f, line * 0x18 + 0x2A);
        FSF_Print("%s", glb_townName[D_006C5128[i]]);
        line++;
    }
    FSF_ChangeCamera(prevCamera);
    prim = B3D_Get2DDrawPrim(0x58E);
    prim->y += work->pad.unk0 * 0x18;
    if (work->texture != -1) {
        prim->unk28 = work->texture;
    } else {
        prim->unk8 &= ~1;
    }
    D_006C5248.unk18 = alpha;
    D_006C5248.unk34 = work->pad.unk6;
    WIN_TitleScrollDraw(&D_006C5248);
    cursor.prim = 0x58D;
    cursor.x = 8;
    cursor.y = 0x2F;
    cursor.w = 0xF8;
    cursor.h = 0x178;
    cursor.alpha = alpha;
    cursor.cursor = work->pad.cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->cursorAnim;
    cursor.unk24 = D_006A88C8;
    WIN_DrawCursor1(&cursor);
}
