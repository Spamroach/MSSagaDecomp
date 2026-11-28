#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct ShopMenuWork { u8 state; u8 kind; u8 camera; s8 cursor; u8 count; u8 item[6]; u8 enable[6]; u8 pressButton; u8 pad12[2]; s32 shopNo; } ShopMenuWork;
extern u16 D_003C98A0;
extern u16 D_003C98C0;
extern s32 D_0059B5F0;
extern Task *D_0059B5F4;
extern s32 D_0059B5FC;
extern char *D_0059B600[][6];
extern char D_005A6170[];
extern char D_005A6178[];
extern s32 D_00658E40[2];
/* code */
/* Shop menu task: moves the cursor with the pad, picks or cancels, blinks the cursor bar and prints the items. */
void func_00582D68(Task *task)
{
    ShopMenuWork *work = (ShopMenuWork *)task->state;
    u8 state = work->state;
    BmapWinWork *win = (BmapWinWork *)D_0059B5F4->state;
    s32 value;
    s32 i;

    if (state == 3) {
        work->state = 1;
    } else if (state == 1) {
        if (D_003C98C0 & 0x4000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == work->count - 1) {
                work->cursor = 0;
            } else {
                work->cursor++;
            }
        } else if (D_003C98A0 & 0x4000) {
            if (work->cursor != work->count - 1) {
                SNDDRV_StartSound(0xFC);
                work->cursor++;
            }
        } else if (D_003C98C0 & 0x1000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == 0) {
                work->cursor = work->count - 1;
            } else {
                work->cursor--;
            }
        } else if (D_003C98A0 & 0x1000) {
            if (work->cursor != 0) {
                SNDDRV_StartSound(0xFC);
                work->cursor--;
            }
        } else if (D_003C98C0 & 0x40) {
            if (work->enable[work->cursor] != 0) {
                SNDDRV_StartSound(0xFD);
                work->pressButton = state;
                work->state = 2;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (D_003C98C0 & 0x20) {
            SNDDRV_StartSound(0xFE);
            work->pressButton = 0;
            work->state = 2;
        }
    }

    if (work->state == 2) {
        win->unk16 = 50;
    } else if (D_0059B5FC != 0) {
        value = win->unk16;
        value += B3D_GetVSyncInterval();
        if (value < 101) {
            win->unk16 = value;
        } else {
            win->unk16 = 100;
            D_0059B5FC = 0;
        }
    } else {
        value = win->unk16;
        value -= B3D_GetVSyncInterval();
        if (value < 0) {
            win->unk16 = 0;
            D_0059B5FC = 1;
        } else {
            win->unk16 = value;
        }
    }
    win->unk10 = work->cursor * 28 + 8;

    if (win->unk3 != 0) {
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 10);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        if (work->kind == 0) {
            FSF_SetRegion(0x7A, 0x7E, 1);
        } else {
            FSF_SetRegion(100, 0x7E, 1);
        }
        FSF_SetFont(0);
        FSF_SetPriority(D_0059B5F0 + 4);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_MoveFocus(1, 10.0f, 9.0f);
        for (i = 0; i < work->count; i++) {
            FSF_MoveFocus(1, 10.0f, i * 28 + 9);
            if (work->enable[i] == 1) {
                FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                FSF_SetFontColor(0x8E, 0x8E, 0x8E, 0xFF);
            }
            if (work->kind == 0 && work->item[i] == 0) {
                FSF_Print(D_005A6170, D_0059B600[work->kind][work->item[i]]);
                if (D_00658E40[0] != 0) {
                    FSF_FlagOn(0x8000);
                    FSF_PrintRegion(D_005A6178, D_00658E40[0]);
                    FSF_FlagOff(0x8000);
                }
            } else if (work->kind == 0 && work->item[i] == 1) {
                FSF_Print(D_005A6170, D_0059B600[work->kind][work->item[i]]);
                if (D_00658E40[1] != 0) {
                    FSF_FlagOn(0x8000);
                    FSF_PrintRegion(D_005A6178, D_00658E40[1]);
                    FSF_FlagOff(0x8000);
                }
            } else {
                FSF_Print(D_005A6170, D_0059B600[work->kind][work->item[i]]);
            }
        }
        FSF_SetRegion(0, 0, 1);
    }
}
