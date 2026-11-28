#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
typedef struct ColorWindowWork { s8 col[11]; u8 unkB; u8 unkC; u8 unkD; u8 padE[2]; s32 no; } ColorWindowWork;
typedef struct ColorWindowMsg { u16 no; u16 unk2; } ColorWindowMsg;
extern Task *D_00591BC4;
extern s32 D_00591BC8;
extern s32 D_00591BCC;
extern s32 D_00591BD0;
extern s32 D_00591BD4;
extern s32 D_00591BDC;
extern char *D_00591BE8[];
extern s16 D_0064FAE4;
extern s32 D_0064FAE8;
extern s32 D_0064FAEC;
extern s32 D_0064FAF0;
extern s32 D_0064FAF4;
extern char *glb_colorName[];
extern s32 TownNaibu_PartsColorNameChangeChk(u8 unitNo);
extern void func_6BA9D0(s32 kind, ColorWindowMsg *msg);
extern void func_6BAA58(void);
extern void func_6BAA78(s32 *result);
/* code */
/* Task of the colour window: cursor/scroll input, the cursor blink, the "cannot change" message and the list of part colours. */
void func_0056C340(Task *task)
{
    ColorWindowMsg msg;
    s32 n;
    ColorWindowWork *work = (ColorWindowWork *)task->state;
    TmapWinWork *win = (TmapWinWork *)D_00591BC4->state;
    s32 i;
    s32 rest;
    s32 y;
    s32 state;

    if (work->unkD != 0) {
        if (work->unkC != 0) {
            func_6BAA58();
            work->unkC = 0;
        }
        if (work->no >= 0) {
            for (i = 0; (u32)i < 6; i++) {
                if (MS_WORK->unkB89[i] != 0xFF && MS_WORK->unkB90[MS_WORK->unkB89[i]].unk0 == work->no) {
                    if (TownNaibu_PartsColorNameChangeChk(i) == 0) {
                        msg.no = work->no;
                        msg.unk2 = 0xFFFF;
                        func_6BA9D0(0x26, &msg);
                        work->unkC = 1;
                    }
                    break;
                }
            }
            work->unkD = 0;
        }
    }

    state = D_00591BC8;
    if (state == 3) {
        D_00591BC8 = 1;
    } else if (state == 1 && work->unkC == 0) {
        if ((sys_padTrig[0] & 0x40) && D_00591BCC != 0) {
            if (work->col[D_00591BD4 + D_0064FAEC] != -1) {
                SNDDRV_StartSound(0xFD);
                D_00591BC8 = 2;
                D_0064FAE8 = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if ((sys_padTrig[0] & 0x20) && D_00591BCC != 0) {
            SNDDRV_StartSound(0xFE);
            D_00591BC8 = 2;
            D_0064FAE8 = 0;
        } else if (sys_padTrig[0] & 2) {
            rest = D_0064FAF4 - (D_00591BD4 + D_0064FAF0);
            if (rest >= D_0064FAF0) {
                rest = D_0064FAF0;
            }
            n = rest;
            if (n != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4 += n;
            } else if (D_0064FAEC != D_0064FAF0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC = D_0064FAF0 - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            n = (D_00591BD4 < D_0064FAF0) ? D_00591BD4 : D_0064FAF0;
            if (n != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4 -= n;
            } else if (D_0064FAEC != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC = 0;
            }
        } else if (sys_padTrig[0] & 0x1000) {
            if (D_0064FAEC == 0 && D_00591BD4 == 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC = D_0064FAF0 - 1;
                if (D_0064FAF4 >= D_0064FAF0) {
                    D_00591BD4 = D_0064FAF4 - D_0064FAF0;
                }
            } else {
                goto up;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
        up:
            if (D_0064FAEC >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC--;
            } else if (D_00591BD4 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4--;
            } else if (D_0064FAEC != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC--;
            }
        } else if (sys_padTrig[0] & 0x4000) {
            if (D_0064FAEC + D_00591BD4 == D_0064FAF4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4 = 0;
                D_0064FAEC = 0;
            } else {
                goto down;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
        down:
            if (D_0064FAEC < D_0064FAF0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC++;
            } else if (D_00591BD4 + D_0064FAEC < D_0064FAF4 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4++;
            } else if (D_0064FAEC < D_0064FAF0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC++;
            }
        }
    }

    if (D_00591BC8 == 2) {
        win->unk16 = 50;
    } else if (D_00591BD0 != 0) {
        n = win->unk16;
        n += B3D_GetVSyncInterval();
        if (n > 100) {
            win->unk16 = 100;
            D_00591BD0 = 0;
        } else {
            win->unk16 = n;
        }
    } else {
        n = win->unk16;
        n -= B3D_GetVSyncInterval();
        if (n < 0) {
            win->unk16 = 0;
            D_00591BD0 = 1;
        } else {
            win->unk16 = n;
        }
    }

    if (work->unkC != 0) {
        win->unk1 = 50;
        win->unk16 = 50;
        func_6BAA78(&n);
        if (n != -1) {
            func_6BAA58();
            D_00591BC8 = 2;
            work->unkC = 0;
            D_0064FAE8 = 0;
        }
    } else {
        win->unk1 = 100;
    }

    win->unk10 = D_0064FAEC * 24 + 12;
    if (win->unk17 != 0) {
        win->unk1C = D_0064FAE4 * D_00591BD4;
        if ((f32)(win->unk22 - 8) < win->unk1C + win->unk18) {
            win->unk1C = (f32)(win->unk22 - 8) - win->unk18;
        }
    }

    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(1);
        FSF_SetPriority((u16)D_00591BDC + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        for (i = 0; i < 11; i++) {
            y = i * 24 + 14;
            FSF_MoveFocus(1, 10.0f, y);
            FSF_Print("%s", D_00591BE8[i]);
            FSF_MoveFocus(1, 81.0f, y);
            if (work->col[i] != -1) {
                FSF_Print("%s", glb_colorName[work->col[i]]);
            } else {
                /* "-----" (full-width minus signs) */
                FSF_Print("\201\174\201\174\201\174\201\174\201\174");
            }
        }
        y = i * 24 + 14;
        FSF_MoveFocus(1, 10.0f, y);
        FSF_Print("All");
        FSF_MoveFocus(1, 81.0f, y);
        FSF_Print("Change all part colors");
    }
}
