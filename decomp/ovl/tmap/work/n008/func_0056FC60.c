#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
extern Task *D_00591CC4;
extern s32 D_00591CC8;
extern s32 D_00591CCC;
extern s32 D_00591CD0;
extern s32 D_00591CD4;
extern u16 D_00591CDC;
extern char *D_00591CE8[5];
extern u16 D_0059E960[3];
extern s16 D_0059E968[3];
extern f32 D_00651B90;
extern s32 D_00651B94;
extern s32 D_00651B98;
extern s32 D_00651B9C;
extern s32 D_00651BA0;
extern s32 D_00651BA8[3];
extern s32 D_00651BB4;
/* code */
/* Upgrade (kyoka) menu task: moves the cursor/scrolls the list, handles decide/cancel, blinks the cursor and prints the three upgrade names with their costs. */
void func_0056FC60(Task *task)
{
    char *color[2] = { "<CL=$ffffffff>", "<CL=$8e8e8eff>" };
    TmapWinWork *win = (TmapWinWork *)D_00591CC4->state;
    s32 state = D_00591CC8;
    s32 step;
    s32 blink;
    s32 i;

    if (state == 3) {
        D_00591CC8 = 1;
    } else if (state == 1) {
        if ((sys_padTrig[0] & 0x40) && D_00591CCC != 0) {
            s32 cost = D_00651BA8[D_00591CD4 + D_00651B98];

            if (cost != -1 && D_00651BB4 != -1 && GAME_FIXED_DATA->unk0 >= cost) {
                SNDDRV_StartSound(0xFD);
                D_00591CC8 = 2;
                D_00651B94 = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if ((sys_padTrig[0] & 0x20) && D_00591CCC != 0) {
            SNDDRV_StartSound(0xFE);
            D_00591CC8 = 2;
            D_00651B94 = 0;
        } else if (sys_padTrig[0] & 2) {
            step = D_00651BA0 - (D_00591CD4 + D_00651B9C);
            if (step >= D_00651B9C) {
                step = D_00651B9C;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4 += step;
            } else if (D_00651B98 != D_00651B9C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651B98 = D_00651B9C - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = D_00651B9C;
            if (D_00591CD4 < step) {
                step = D_00591CD4;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4 -= step;
            } else if (D_00651B98 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B98 = 0;
            }
        } else if (sys_padTrig[0] & 0x1000) {
            if (D_00651B98 == 0 && D_00591CD4 == 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B98 = D_00651B9C - 1;
                if (D_00651BA0 >= D_00651B9C) {
                    D_00591CD4 = D_00651BA0 - D_00651B9C;
                }
            } else {
                goto up;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
up:
            if (D_00651B98 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_00651B98--;
            } else if (D_00591CD4 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4--;
            } else if (D_00651B98 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B98--;
            }
        } else if (sys_padTrig[0] & 0x4000) {
            if (D_00651B98 + D_00591CD4 == D_00651BA0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4 = 0;
                D_00651B98 = 0;
            } else {
                goto down;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
down:
            if (D_00651B98 < D_00651B9C - 2) {
                SNDDRV_StartSound(0xFC);
                D_00651B98++;
            } else if (D_00591CD4 + D_00651B98 < D_00651BA0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4++;
            } else if (D_00651B98 < D_00651B9C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651B98++;
            }
        }
    }

    if (D_00591CC8 == 2) {
        win->unk16 = 50;
    } else if (D_00591CD0 != 0) {
        blink = win->unk16;
        blink += B3D_GetVSyncInterval();
        if (blink <= 100) {
            win->unk16 = blink;
        } else {
            win->unk16 = 100;
            D_00591CD0 = 0;
        }
    } else {
        blink = win->unk16;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            win->unk16 = 0;
            D_00591CD0 = 1;
        } else {
            win->unk16 = blink;
        }
    }

    win->unk10 = D_0059E960[D_00651B98];
    if (win->unk17 != 0) {
        f32 limit;

        win->unk1C = D_00651B90 * (f32)D_00591CD4;
        limit = (f32)(win->unk22 - 8);
        if (limit < win->unk1C + win->unk18) {
            win->unk1C = limit - win->unk18;
        }
    }

    if (win->unk3 != 0) {
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetPriority(D_00591CDC + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        for (i = 0; i < 3; i++) {
            FSF_SetFont(0);
            FSF_MoveFocus(1, 7.0f, D_0059E968[i]);
            if (D_00651BA8[i] == -1 || D_00651BB4 == -1 || GAME_FIXED_DATA->unk0 < D_00651BA8[i]) {
                FSF_Print("%s%s</CL>", color[1], D_00591CE8[i]);
            } else {
                FSF_Print("%s%s</CL>", color[0], D_00591CE8[i]);
            }
            FSF_MoveFocus(1, 152.0f, D_0059E968[i]);
            if (D_00651BA8[i] == -1) {
                FSF_Print("%s%s</CL>", color[1], D_00591CE8[4]);
            } else if (D_00651BB4 == -1) {
                /* "%s-----</CL>" (full-width dashes) */
                FSF_Print("%s\201\174\201\174\201\174\201\174\201\174</CL>", color[1]);
            } else if (GAME_FIXED_DATA->unk0 < D_00651BA8[i]) {
                FSF_Print("%s%6d Ct</CL>", color[1], D_00651BA8[i]);
            } else {
                FSF_Print("%s%6d Ct</CL>", color[0], D_00651BA8[i]);
            }
        }
    }
}
