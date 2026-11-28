#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvListWork { s16 floorIdx[10]; u8 enable[10]; } EvListWork;
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_00596C90;
extern Task *D_00596C94;
extern s32 D_00596C98;
extern s32 D_00596C9C;
extern s32 D_00596CA0;
extern s32 D_00596CA8;
extern s16 D_00596CB0[];
extern f32 D_0063EDF8;
extern s32 D_0063EDFC;
extern s32 D_0063EE00;
extern s32 D_0063EE04;
extern s32 D_0063EE08;
/* code */
/* Event list task: moves the cursor/page with the pad, blinks the cursor, scrolls the bar and prints the floor names. */
void func_0055B258(Task *task)
{
    EvListWork *work = (EvListWork *)D_00596C90->state;
    BmapWinWork *win = (BmapWinWork *)D_00596C94->state;
    s32 step;
    s32 i;
    s32 floor;
    u16 trig;

    if (D_00596C98 == 3) {
        D_00596C98 = 1;
    } else if (D_00596C98 == 1) {
        trig = sys_padTrig[0];
        if (trig & 0x40) {
            if (work->enable[D_00596CA0 + D_0063EE00] == 1) {
                SNDDRV_StartSound(0xFD);
                D_00596C98 = 2;
                D_0063EDFC = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (trig & 0x20) {
            SNDDRV_StartSound(0xFE);
            D_00596C98 = 2;
            D_0063EDFC = 0;
        } else if (trig & 2) {
            step = D_0063EE08 - (D_00596CA0 + D_0063EE04);
            step = (step < D_0063EE04) ? step : D_0063EE04;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0 += step;
            } else if (D_0063EE00 != D_0063EE04 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00 = D_0063EE04 - 1;
            }
        } else if (trig & 1) {
            step = (D_00596CA0 < D_0063EE04) ? D_00596CA0 : D_0063EE04;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0 -= step;
            } else if (D_0063EE00 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00 = 0;
            }
        } else if (trig & 0x1000) {
            if (D_0063EE00 == 0 && D_00596CA0 == 0) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00 = D_0063EE04 - 1;
                if (D_0063EE08 >= D_0063EE04) {
                    D_00596CA0 = D_0063EE08 - D_0063EE04;
                }
            } else {
                goto cursor_up;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
        cursor_up:
            if (D_0063EE00 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00--;
            } else if (D_00596CA0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0--;
            } else if (D_0063EE00 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00--;
            }
        } else if (trig & 0x4000) {
            if (D_0063EE00 + D_00596CA0 == D_0063EE08 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0 = 0;
                D_0063EE00 = 0;
            } else {
                goto cursor_down;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
        cursor_down:
            if (D_0063EE00 < D_0063EE04 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00++;
            } else if (D_00596CA0 + D_0063EE00 < D_0063EE08 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0++;
            } else if (D_0063EE00 < D_0063EE04 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00++;
            }
        }
    }

    /* cursor blink */
    if (D_00596C98 == 2) {
        win->unk16 = 50;
    } else if (D_00596C9C != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_00596C9C = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_00596C9C = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_0063EE00 * 28 + 8;

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_0063EDF8 * (f32)D_00596CA0;
        if ((f32)(win->unk22 - 8) < win->unk1C + win->unk18) {
            win->unk1C = (f32)(win->unk22 - 8) - win->unk18;
        }
    }

    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(0);
        FSF_FlagOn(0x8000);
        FSF_SetPriority((u16)D_00596CA8 + 4);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_0063EE04; i++) {
            if (work->enable[i + D_00596CA0] == 1) {
                FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                FSF_SetFontColor(0xDC, 0xD6, 0x85, 0xFF);
            }
            floor = D_00596CB0[work->floorIdx[i + D_00596CA0]];
            if (floor < 0) {
                /* basement floors */
                if (floor >= -9) {
                    FSF_MoveFocus(1, 34.0f, i * 28 + 9);
                } else if (floor >= -99) {
                    FSF_MoveFocus(1, 25.0f, i * 28 + 9);
                } else {
                    FSF_MoveFocus(1, 17.0f, i * 28 + 9);
                }
                FSF_Print("B%dF", floor < 0 ? -floor : floor);
            } else if (floor == D_00596CB0[0]) {
                FSF_MoveFocus(1, 12.0f, i * 28 + 9);
                FSF_Print("Cancel");
            } else if (floor == D_00596CB0[17]) {
                FSF_MoveFocus(1, 54.0f, i * 28 + 9);
                FSF_Print("R");
            } else {
                FSF_MoveFocus(1, 44.0f, i * 28 + 9);
                FSF_Print("%dF", floor);
            }
        }
    }
}
