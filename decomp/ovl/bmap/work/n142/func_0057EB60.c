#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct PilotListWork { s16 charNo[6]; u8 enable[6]; u8 kind[6]; char name[6][14]; char msName[6][18]; } PilotListWork;
extern Task *D_0059AD94;
extern Task *D_0059AD98;
extern s32 D_0059AD9C;
extern s32 D_0059ADA0;
extern s32 D_0059ADA4;
extern s32 D_0059ADAC;
extern char D_005A5FF0[];
extern char D_005A5FF8[];
extern char D_005A6000[];
extern char D_005A6028[];
extern s32 D_00658A08;
extern s32 D_00658A0C;
extern s32 D_00658A10;
extern s32 D_00658A14;
extern u32 D_00658A18;
extern u16 D_003C98A0;
extern u16 D_003C98C0;
/* code */
/* Pilot list task: moves the cursor/scroll with the pad, blinks the cursor bar and prints the pilots. */
void func_0057EB60(Task *task)
{
    PilotListWork *work;
    BmapWinWork *win;
    s32 step;
    s32 value;
    s32 i;
    s32 shade;

    work = (PilotListWork *)D_0059AD94->state;
    win = (BmapWinWork *)D_0059AD98->state;
    if (D_0059AD9C == 3) {
        D_0059AD9C = 1;
    } else if (D_0059AD9C == 1) {
        if (D_0059ADA0 == 2) {
            if (D_003C98C0 & 4) {
                if (D_00658A0C == 0 && D_00658A10 == 0) {
                    if (D_00658A14 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00658A0C = D_00658A14 - 1;
                    if ((s32)D_00658A18 >= D_00658A14) {
                        D_00658A10 = D_00658A18 - D_00658A14;
                    }
                } else if (D_00658A0C < 2) {
                    if (D_00658A10 != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A10--;
                    } else if (D_00658A0C != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A0C--;
                    }
                } else {
                    SNDDRV_StartSound(0xFC);
                    D_00658A0C--;
                }
                D_00658A08 = 2;
            } else if (D_003C98C0 & 8) {
                if (D_00658A0C + D_00658A10 == D_00658A18 - 1) {
                    if (D_00658A14 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00658A10 = 0;
                    D_00658A0C = 0;
                } else if (D_00658A0C >= D_00658A14 - 2) {
                    if (D_00658A0C + D_00658A10 < (s32)D_00658A18 - 2) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A10++;
                    } else if (D_00658A0C < D_00658A14 - 1) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A0C++;
                    }
                } else {
                    SNDDRV_StartSound(0xFC);
                    D_00658A0C++;
                }
                D_00658A08 = 2;
            }
        } else if ((D_003C98C0 & 0x40) && D_0059ADA0 != 0) {
            if (work->enable[D_00658A10 + D_00658A0C] == 1) {
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
            D_00658A08 = 1;
            D_0059AD9C = 2;
        } else if ((D_003C98C0 & 0x20) && D_0059ADA0 != 0) {
            SNDDRV_StartSound(0xFE);
            D_0059AD9C = 2;
            D_00658A08 = 0;
        } else if (D_003C98C0 & 2) {
            step = D_00658A18 - (D_00658A10 + D_00658A14);
            if (step >= D_00658A14) {
                step = D_00658A14;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A10 += step;
            } else if (D_00658A0C != D_00658A14 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C = D_00658A14 - 1;
            }
        } else if (D_003C98C0 & 1) {
            step = D_00658A14;
            if (D_00658A10 < D_00658A14) {
                step = D_00658A10;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A10 -= step;
            } else if (D_00658A0C != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C = 0;
            }
        } else if (D_003C98C0 & 0x1000) {
            if (D_00658A0C != 0 || D_00658A10 != 0) {
                goto cursor_up;
            }
            SNDDRV_StartSound(0xFC);
            D_00658A0C = D_00658A14 - 1;
            if ((s32)D_00658A18 >= D_00658A14) {
                D_00658A10 = D_00658A18 - D_00658A14;
            }
        } else if (D_003C98A0 & 0x1000) {
        cursor_up:
            if (D_00658A0C >= 2) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C--;
            } else if (D_00658A10 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A10--;
            } else if (D_00658A0C != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C--;
            }
        } else if (D_003C98C0 & 0x4000) {
            if (D_00658A0C + D_00658A10 != D_00658A18 - 1) {
                goto cursor_down;
            }
            SNDDRV_StartSound(0xFC);
            D_00658A10 = 0;
            D_00658A0C = 0;
        } else if (D_003C98A0 & 0x4000) {
        cursor_down:
            if (D_00658A0C < D_00658A14 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C++;
            } else if (D_00658A10 + D_00658A0C < (s32)D_00658A18 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00658A10++;
            } else if (D_00658A0C < D_00658A14 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C++;
            }
        }
    }

    if (D_0059AD9C == 2) {
        win->unk16 = 50;
    } else if (D_0059ADA4 != 0) {
        value = win->unk16;
        value += B3D_GetVSyncInterval();
        if (value < 101) {
            win->unk16 = value;
        } else {
            win->unk16 = 100;
            D_0059ADA4 = 0;
        }
    } else {
        value = win->unk16;
        value -= B3D_GetVSyncInterval();
        if (value < 0) {
            win->unk16 = 0;
            D_0059ADA4 = 1;
        } else {
            win->unk16 = value;
        }
    }
    win->unk10 = D_00658A0C * 24 + 41;

    if (win->unk3 != 0) {
        /* called with the window's unsigned width/height unconverted */
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(1);
        FSF_SetPriority(D_0059ADAC + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 0xFF);
        FSF_MoveFocus(1, 22.0f, 9.0f);
        FSF_Print(D_005A5FF8);
        FSF_MoveFocus(1, 108.0f, 9.0f);
        FSF_Print(D_005A6000);
        for (i = 0; i < (s32)D_00658A18; i++) {
            shade = work->enable[i] ? 0xFF : 0x80;
            FSF_SetFontColor(shade, shade, shade, 0xFF);
            FSF_MoveFocus(1, 9.0f, i * 24 + 43);
            FSF_Print(D_005A6028, (s8)work->kind[i], work->name[i]);
            FSF_MoveFocus(1, 150.0f, i * 24 + 43);
            FSF_Print(D_005A5FF0, work->msName[i]);
        }
    }
}
