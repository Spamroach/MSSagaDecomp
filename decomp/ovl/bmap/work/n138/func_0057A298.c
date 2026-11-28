#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct MSListWork { s8 kind[52]; char name[52][18]; s8 total[52]; u8 enable[52]; s32 msNo[52]; } MSListWork;
extern Task *D_0059ACF8;
extern Task *D_0059ACFC;
extern s32 D_0059AD04;
extern s32 D_0059AD08;
extern s32 D_0059AD0C;
extern s32 D_0059AD14;
typedef struct MSListPos { u16 x; u16 y; } MSListPos;
extern MSListPos D_005A5BC8[6];
extern s16 D_005A5BE0[6];
extern char D_005A5BF0[];
extern f32 D_00657E20;
extern s32 D_00657E28;
extern s32 D_00657E2C;
extern s32 D_00657E30;
extern u16 D_003C98C0;
extern u16 D_003C98A0;
/* code */
/* MS list task: cursor/page input (with wrap-around), cursor blink, scroll bar and the list of MS with their level. */
void func_0057A298(Task *task)
{
    MSListWork *work = (MSListWork *)D_0059ACF8->state;
    BmapWinWork *win = (BmapWinWork *)D_0059ACFC->state;
    s32 step;
    s32 blink;
    s32 i;
    s32 color;
    s32 kind;
    s32 alpha;
    f32 y;

    if (D_0059AD00 == 3) {
        D_0059AD00 = 1;
    } else if (D_0059AD00 == 1) {
        if (D_0059AD04 == 2) {
            if (D_003C98C0 & 4) {
                if (D_00657E28 == 0 && D_0059AD0C == 0) {
                    if (D_00657E2C >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00657E28 = D_00657E2C - 1;
                    if (D_00657E30 >= D_00657E2C) {
                        D_0059AD0C = D_00657E30 - D_00657E2C;
                    }
                } else if (D_00657E28 < 2) {
                    if (D_0059AD0C != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_0059AD0C--;
                    } else if (D_00657E28 != 0) {
                        goto cursorUp;
                    }
                } else {
                cursorUp:
                    SNDDRV_StartSound(0xFC);
                    D_00657E28--;
                }
            } else if (D_003C98C0 & 8) {
                if (D_00657E28 + D_0059AD0C == D_00657E30 - 1) {
                    if (D_00657E2C >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_0059AD0C = 0;
                    D_00657E28 = 0;
                } else if (D_00657E28 < D_00657E2C - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_00657E28++;
                } else if (D_00657E28 + D_0059AD0C < D_00657E30 - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_0059AD0C++;
                } else if (D_00657E28 < D_00657E2C - 1) {
                    SNDDRV_StartSound(0xFC);
                    D_00657E28++;
                }
            } else {
                goto anim;
            }
            D_00657E24 = 2;
        } else if ((D_003C98C0 & 0x40) && D_0059AD04 != 0) {
            if (work->enable[D_00657E28 + D_0059AD0C] != 0) {
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
            D_0059AD00 = 2;
            D_00657E24 = 1;
        } else if ((D_003C98C0 & 0x20) && D_0059AD04 != 0) {
            SNDDRV_StartSound(0xFE);
            D_0059AD00 = 2;
            D_00657E24 = 0;
        } else if (D_003C98C0 & 2) {
            step = D_00657E30 - (D_0059AD0C + D_00657E2C);
            if (step >= D_00657E2C) {
                step = D_00657E2C;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD0C += step;
            } else if (D_00657E28 != D_00657E2C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00657E28 = D_00657E2C - 1;
            }
        } else if (D_003C98C0 & 1) {
            step = D_00657E2C;
            if (D_0059AD0C < step) {
                step = D_0059AD0C;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD0C -= step;
            } else if (D_00657E28 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657E28 = 0;
            }
        } else if ((D_003C98C0 & 0x1000) || (D_003C98A0 & 0x1000)) {
            if ((D_003C98C0 & 0x1000) && D_00657E28 == 0 && D_0059AD0C == 0) {
                if (D_00657E2C >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_00657E28 = D_00657E2C - 1;
                if (D_00657E30 >= D_00657E2C) {
                    D_0059AD0C = D_00657E30 - D_00657E2C;
                }
            } else if (D_00657E28 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_00657E28--;
            } else if (D_0059AD0C != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD0C--;
            } else if (D_00657E28 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657E28--;
            }
        } else if ((D_003C98C0 & 0x4000) || (D_003C98A0 & 0x4000)) {
            if ((D_003C98C0 & 0x4000) && D_00657E28 + D_0059AD0C == D_00657E30 - 1) {
                if (D_00657E2C >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_0059AD0C = 0;
                D_00657E28 = 0;
            } else if (D_00657E28 < D_00657E2C - 2) {
                SNDDRV_StartSound(0xFC);
                D_00657E28++;
            } else if (D_0059AD0C + D_00657E28 < D_00657E30 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0059AD0C++;
            } else if (D_00657E28 < D_00657E2C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00657E28++;
            }
        }
    }
anim:
    if (D_0059AD00 == 2) {
        win->unk16 = 50;
    } else if (D_0059AD08 != 0) {
        blink = win->unk16;
        blink += B3D_GetVSyncInterval();
        if (blink < 101) {
            win->unk16 = blink;
        } else {
            win->unk16 = 100;
            D_0059AD08 = 0;
        }
    } else {
        blink = win->unk16;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            win->unk16 = 0;
            D_0059AD08 = 1;
        } else {
            win->unk16 = blink;
        }
    }
    win->unk10 = D_005A5BC8[D_00657E28].y;
    if (win->unk17 != 0) {
        f32 limit;

        win->unk1C = D_00657E20 * (f32)D_0059AD0C;
        limit = (f32)(win->unk22 - 8);
        if (limit < win->unk1C + win->unk18) {
            win->unk1C = limit - win->unk18;
        }
    }
    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(1);
        FSF_SetPriority((u16)D_0059AD14 + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        alpha = win->unk1;
        FSF_SetColor(alpha * 255 / 100, alpha * 255 / 100, alpha * 255 / 100, 0xFF);
        FSF_MoveFocus(1, 22.0f, 9.0f);
        FSF_Print("MS List");
        FSF_MoveFocus(1, 108.0f, 9.0f);
        /* "<CL=$5ed991>(triangle)</CL> button: Status" */
        FSF_Print("<CL=$5ed991>\201\242</CL> button: Status");
        for (i = 0; i < D_00657E2C; i++) {
            color = work->enable[i + D_0059AD0C] != 0 ? 0xFF : 0x80;
            FSF_SetFontColor(color, color, color, 0xFF);
            FSF_MoveFocus(1, 9.0f, (f32)D_005A5BE0[i]);
            kind = work->kind[i + D_0059AD0C];
            if (kind == -1) {
                /* "(cross)" */
                FSF_Print("\201\176");
            } else if (kind != 0) {
                FSF_Print("%d", kind);
            }
            y = (f32)D_005A5BE0[i];
            FSF_MoveFocus(1, 30.0f, y);
            FSF_Print(D_005A5BF0, work->name[i + D_0059AD0C]);
            FSF_MoveFocus(1, 197.0f, y);
            FSF_Print("L%2d", work->total[i + D_0059AD0C]);
        }
    }
}
