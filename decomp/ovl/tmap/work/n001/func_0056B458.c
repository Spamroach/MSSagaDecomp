#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
extern Task *D_00591B14;
extern s32 D_00591B18;
extern s32 D_00591B1C;
extern s32 D_00591B20;
extern B3dRGBA D_00591B28[];
extern const u16 D_0059E638[];
extern const s16 D_0059E650[];
extern f32 D_0064FAC4;
extern s32 D_0064FAC8;
extern s32 D_0064FACC;
extern s32 D_0064FAD0;
extern s32 D_0064FAD4;
extern s32 D_0064FAD8;
extern s32 D_0064FADC;
extern s32 D_0064FAE0;
extern char *glb_colorName[];
/* code */
/* Task of the colour list: cursor/scroll input, cursor blink and scroll bar, then prints the visible colour names and tints their chips. */
void func_0056B458(Task *task)
{
    TmapWinWork *win = (TmapWinWork *)D_00591B14->state;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 step;

    if (D_00591B18 == 3) {
        D_00591B18 = 1;
    } else if (D_00591B18 == 1) {
        if ((sys_padTrig[0] & 0x40) && D_0064FAC8 != 0) {
            SNDDRV_StartSound(0xFD);
            D_00591B18 = 2;
            D_0064FACC = 1;
        } else if (sys_padTrig[0] & 2) {
            step = D_0064FAE0 - (D_0064FAD8 + D_0064FADC);
            if (D_0064FADC < step) {
                step = D_0064FADC;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8 += step;
            } else if (D_0064FAD0 != D_0064FADC - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0 = D_0064FADC - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = D_0064FAD8;
            if (D_0064FADC < step) {
                step = D_0064FADC;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8 -= step;
            } else if (D_0064FAD0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0 = 0;
            }
        } else if (sys_padTrig[0] & 0x1000) {
            if (D_0064FAD0 == 0 && D_0064FAD8 == 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0 = D_0064FADC - 1;
                if (D_0064FAE0 >= D_0064FADC) {
                    D_0064FAD8 = D_0064FAE0 - D_0064FADC;
                }
            } else if (D_0064FAD0 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            } else if (D_0064FAD8 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8--;
            } else if (D_0064FAD0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
            if (D_0064FAD0 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            } else if (D_0064FAD8 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8--;
            } else if (D_0064FAD0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            }
        } else if (sys_padTrig[0] & 0x4000) {
            if (D_0064FAD0 + D_0064FAD8 == D_0064FAE0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8 = 0;
                D_0064FAD0 = 0;
            } else if (D_0064FAD0 < D_0064FADC - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            } else if (D_0064FAD0 + D_0064FAD8 < D_0064FAE0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8++;
            } else if (D_0064FAD0 < D_0064FADC - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            if (D_0064FAD0 < D_0064FADC - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            } else if (D_0064FAD8 + D_0064FAD0 < D_0064FAE0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8++;
            } else if (D_0064FAD0 < D_0064FADC - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            }
        } else if ((sys_padTrig[0] & 0x20) && D_0064FAC8 != 0) {
            SNDDRV_StartSound(0xFE);
            D_00591B18 = 2;
            D_0064FACC = 0;
        }
    }

    /* cursor blink */
    if (D_00591B18 == 2) {
        win->unk16 = 50;
    } else if (D_0064FAD4 != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_0064FAD4 = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_0064FAD4 = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_0059E638[D_0064FAD0];

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_0064FAC4 * (f32)D_0064FAD8;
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
        FSF_SetPriority((u16)D_00591B20 + 4);
        FSF_SetFontColor(255, 255, 255, 255);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_0064FADC; i++) {
            FSF_MoveFocus(1, 12.0f, D_0059E650[i]);
            FSF_Print(glb_colorName[D_0064FAD8 + i]);
            prim = B3D_Get2DDrawPrim(D_00591B1C + i);
            if (D_0064FAD8 + i == 0) {
                prim->unk8 &= ~1;
            } else {
                prim->unk8 |= 1;
                prim->color = D_00591B28[D_0064FAD8 + i - 1];
            }
        }
    } else {
        for (i = 0; i < D_0064FADC; i++) {
            prim = B3D_Get2DDrawPrim(D_00591B1C + i);
            prim->unk8 &= ~1;
        }
    }
}
