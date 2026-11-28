#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_0059AD70;
extern Task *D_0059AD74;
extern s32 D_0059AD78;
extern s32 D_0059AD7C;
extern s32 D_0059AD80;
extern s32 D_0059AD84;
extern s32 D_0059AD88;
extern s32 D_0059AD8C;
extern u16 D_005A5F18[];
extern s16 D_005A5F38[];
extern u16 D_005A5F58[]; /* kind icon texture offsets: {u, v} pairs */
extern u16 D_00657E60[];
extern s8 D_00658610[];
extern f32 D_006589E8;
extern s32 D_006589EC;
extern s32 D_006589F0;
extern s32 D_006589F4;
extern s32 D_006589F8;
extern s32 D_006589FC;
/* code */
/* Task of the parts list: cursor/scroll input, cursor blink and scroll bar, then prints the visible parts with their stock counts and sets their kind icons. */
void func_0057DA70(Task *task)
{
    const char *colors[2] = { "<CL=$8e8e8eff>", "<CL=$ffffffff>" };
    BmapWinWork *win = (BmapWinWork *)D_0059AD74->state;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 step;
    s32 kind;
    f32 y;

    if (D_0059AD78 == 3) {
        D_0059AD78 = 1;
    } else if (D_0059AD78 == 1) {
        if ((sys_padTrig[0] & 0x40) && D_0059AD7C != 0) {
            if (D_00658610[D_0059AD84 + D_006589F0] > 0) {
                SNDDRV_StartSound(0xFD);
                D_0059AD78 = 2;
                D_006589EC = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if ((sys_padTrig[0] & 0x20) && D_0059AD7C != 0) {
            SNDDRV_StartSound(0xFE);
            D_0059AD78 = 2;
            D_006589EC = 0;
        } else if (sys_padTrig[0] & 2) {
            step = D_006589F8 - (D_0059AD84 + D_006589F4);
            step = (step >= D_006589F4) ? D_006589F4 : step;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84 += step;
            } else if (D_006589F0 != D_006589F4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_006589F0 = D_006589F4 - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = (D_0059AD84 < D_006589F4) ? D_0059AD84 : D_006589F4;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84 -= step;
            } else if (D_006589F0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006589F0 = 0;
            }
        } else if ((sys_padTrig[0] & 0x1000) || (sys_padRepeat[0] & 0x1000)) {
            if ((sys_padTrig[0] & 0x1000) && D_006589F0 == 0 && D_0059AD84 == 0) {
                if (D_006589F4 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_006589F0 = D_006589F4 - 1;
                if (D_006589F8 >= D_006589F4) {
                    D_0059AD84 = D_006589F8 - D_006589F4;
                }
            } else if (D_006589F0 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_006589F0--;
            } else if (D_0059AD84 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84--;
            } else if (D_006589F0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006589F0--;
            }
        } else if ((sys_padTrig[0] & 0x4000) || (sys_padRepeat[0] & 0x4000)) {
            if ((sys_padTrig[0] & 0x4000) && D_006589F0 + D_0059AD84 == D_006589F8 - 1) {
                if (D_006589F4 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_006589F0 = 0;
                D_0059AD84 = 0;
            } else if (D_006589F0 < D_006589F4 - 2) {
                SNDDRV_StartSound(0xFC);
                D_006589F0++;
            } else if (D_0059AD84 + D_006589F0 < D_006589F8 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84++;
            } else if (D_006589F0 < D_006589F4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_006589F0++;
            }
        }
    } else if (D_0059AD78 == 4) {
        SYS_DelTask(D_0059AD70);
        win = (BmapWinWork *)D_0059AD74->state;
        win->unk0 = 1;
        D_0059AD78 = 0;
        D_0059AD70 = NULL;
        D_0059AD74 = NULL;
        for (i = 0; i < 14; i++) {
            B3D_UnLink2DDrawPrim(D_0059AD88 + i);
        }
        return;
    }

    /* cursor blink */
    if (D_0059AD78 == 2) {
        win->unk16 = 50;
    } else if (D_0059AD80 != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_0059AD80 = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_0059AD80 = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_005A5F18[D_006589F0];

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_006589E8 * (f32)D_0059AD84;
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
        FSF_SetPriority((u16)D_0059AD8C + 4);
        FSF_SetFontColor(255, 255, 255, 255);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_006589F4; i++) {
            y = D_005A5F38[i];
            FSF_MoveFocus(1, 29.0f, y);
            if (D_00657E60[D_0059AD84 + i] == 0xFFFE) {
                FSF_Print("Cancel");
            } else if (D_00657E60[D_0059AD84 + i] == 0xFFFF) {
                FSF_Print("Remove Part");
            } else {
                kind = D_00658610[D_0059AD84 + i] > 0;
                FSF_Print("%s%s</CL>", colors[kind], (char *)&GLB_DATA->unk22FC[D_00657E60[D_0059AD84 + i]]);
                FSF_MoveFocus(1, 200.0f, y);
                FSF_FlagOn(0x8000);
                if (D_00658610[D_0059AD84 + i] > 0) {
                    FSF_Print("%2d", D_00658610[D_0059AD84 + i]);
                } else {
                    FSF_Print("<CL=$8e8e8eff>\201\100\201\174</CL>"); /* grey full-width space + dash */
                }
                FSF_FlagOff(0x8000);
            }
        }
    }
    if (win->unk3 != 0 && D_006589FC == 6) {
        for (i = 0; i < D_006589F4; i++) {
            prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
            prim->unk8 |= 1;
            if (D_00657E60[D_0059AD84 + i] != 0xFFFE && D_00657E60[D_0059AD84 + i] != 0xFFFF) {
                kind = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[D_00657E60[D_0059AD84 + i]].unk20].unk1;
            } else {
                kind = 0;
            }
            prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
            if (kind == 0) {
                prim->unk8 &= ~1;
            } else {
                u16 u = D_005A5F58[kind * 2];
                u16 v = (D_005A5F58 + 1)[kind * 2]; /* the v half of the pair */
                prim->unk2C = v;
                prim->unk2A = u;
            }
        }
    } else {
        for (i = 0; i < D_006589F4; i++) {
            prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
            prim->unk8 &= ~1;
        }
    }
}
