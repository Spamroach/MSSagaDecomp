#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
typedef struct KyokaUnitRec { u8 msNo; u8 pad1[0xB]; } KyokaUnitRec;
typedef struct KyokaMsPart { u16 type; u16 item; } KyokaMsPart;
typedef struct KyokaMsRec { u8 pad0[0x22]; KyokaMsPart parts[6]; u8 pad3A[0x42]; } KyokaMsRec;
typedef struct KyokaStockItem { u8 unk0; u8 pad1[0x1D]; u8 icon; u8 kind; u16 no; u8 pad22[6]; } KyokaStockItem;
typedef struct KyokaEquipInfo { u8 pad0[2]; u16 unk2; u8 pad4[6]; s16 unkA; u8 padC[2]; u8 unkE; u8 padF[0x11]; } KyokaEquipInfo;
typedef struct KyokaGlbData { s32 money; u8 pad4[0x7AE]; s8 count[983]; u8 unitIndex[6]; u8 padB8F; KyokaUnitRec unit[6]; u8 padBD8[0x11D0]; KyokaMsRec ms[11]; KyokaStockItem item[983]; u8 padBC94[0x314]; KyokaEquipInfo equip[440]; } KyokaGlbData;
#define KYOKA_GLB ((KyokaGlbData *)0x01FDD000)
extern s32 sobiChuItemCnt(s32 itemNo);
extern s32 func_0056F188(s32 itemIdx);
extern s32 win_texHIdxList[];
extern Task *D_00591C34;
extern Task *D_00591C38;
extern Task *D_00591C3C;
extern Task *D_00591C40;
extern s32 D_00591C44;
extern s32 D_00591C48;
extern s32 D_00591C4C;
extern char *D_00591C58[4];
extern char *D_00591C68;
extern s8 D_00591C6C;
extern u16 D_0064FB00[];
extern s32 D_00650308[];
extern u8 D_00651318[];
extern s8 D_00651720[0x404];
extern f32 D_00651B24;
extern s32 D_00651B28;
extern s32 D_00651B2C;
extern s32 D_00651B30;
extern s32 D_00651B34;
extern s32 D_00651B38;
extern s32 D_00651B3C;
extern s32 D_00651B40;
extern s32 D_00651B44;
extern s32 D_00651B48;
extern s32 D_00651B4C;
extern s32 D_00651B54;
extern s32 D_00651B58;
extern s32 D_00651B5C;
extern s32 D_00651B60;
extern s8 D_00651B64;
extern s32 D_00651B68[6];
extern s16 D_00651B80[6];
extern u16 D_00651B8C;
extern s8 D_00651B8E;
/* code */
/* Task of the shop's item list: cursor/scroll and amount input, then draws the list, total, owned and equip windows. */
void func_0056DED0(void)
{
    char *colorTag[2] = { "<CL=$ffffffff>", "<CL=$8e8e8eff>" };
    TmapWinWork *win = (TmapWinWork *)D_00591C34->state;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 idx;
    s32 num;      /* item number, then how many of it can be traded */
    s32 tmp;      /* shared scratch: rows per page, pad repeat bits, item number */
    s32 equipped; /* value of the part a unit has equipped */
    s32 value;    /* price of the chosen item; value of the item in the equip window */
    s32 cursorY;
    s32 afford;
    s32 step;
    s32 amount;
    s32 blink;
    s32 grayed;
    f32 y;
    f32 limit;

    for (i = 0; i < 2; i++) {
        s32 id = i + 10;

        prim = B3D_Get2DDrawPrim(D_00591C48 + id);
        prim->unk8 &= ~1;
    }

    if (D_00591C44 == 4) {
        D_00591C44 = 1;
    } else if (D_00591C44 == 1) {
        D_00651B5C = 0;
        D_00651B64 = 0;
        if ((sys_padTrig[0] & 0x40) && D_00651B28 != 0) {
            idx = D_00651B38 + D_00651B30;
            if (D_00651318[idx] == 0) {
                value = D_00650308[idx];
                num = D_0064FB00[idx];
                D_00651B58 = value;
                if (D_00651B44 != 0) {
                    if (D_00651720[idx] == -1) {
                        num = KYOKA_GLB->count[num] - sobiChuItemCnt(num);
                    } else {
                        num = 1;
                    }
                    if (KYOKA_GLB->money > 999998) {
                        afford = 0;
                    } else {
                        afford = (999999 - KYOKA_GLB->money + (D_00651B58 > 0 ? D_00651B58 : 1) - 1) / (D_00651B58 > 0 ? D_00651B58 : 1);
                    }
                } else {
                    num = 99 - KYOKA_GLB->count[num];
                    afford = KYOKA_GLB->money / (value > 0 ? value : 1);
                }
                D_00651B48 = 1;
                D_00651B4C = num < afford ? num : afford;
                if (D_00651B4C > 0) {
                    D_00651B64 = 1;
                    SNDDRV_StartSound(0xFD);
                    D_00591C44 = 2;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (sys_padTrig[0] & 2) {
            tmp = D_00651B3C;
            step = D_00651B40 - (D_00651B38 + tmp);
            if (tmp < step) {
                step = tmp;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B38 += step;
            } else if (D_00651B30 != tmp - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651B30 = D_00651B3C - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = D_00651B38;
            if (D_00651B3C < step) {
                step = D_00651B3C;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B38 -= step;
            } else if (D_00651B30 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B30 = 0;
            }
        } else if ((sys_padRepeat[0] & 0x1000) || (sys_padTrig[0] & 0x1000)) {
            if (D_00651B30 > 1) {
                SNDDRV_StartSound(0xFC);
                D_00651B30--;
            } else if (D_00651B38 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B38--;
            } else if (D_00651B30 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B30--;
            } else if (sys_padTrig[0] & 0x1000) {
                SNDDRV_StartSound(0xFC);
                D_00651B30 = D_00651B3C - 1;
                if (D_00651B40 >= D_00651B3C) {
                    D_00651B38 = D_00651B40 - D_00651B3C;
                }
            }
        } else if ((sys_padRepeat[0] & 0x4000) || (sys_padTrig[0] & 0x4000)) {
            if (D_00651B30 < D_00651B3C - 2) {
                SNDDRV_StartSound(0xFC);
                D_00651B30++;
            } else if (D_00651B38 + D_00651B30 < D_00651B40 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00651B38++;
            } else if (D_00651B30 < D_00651B3C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651B30++;
            } else if (D_00651B38 + D_00651B30 >= D_00651B40 - 1) {
                if (sys_padTrig[0] & 0x4000) {
                    SNDDRV_StartSound(0xFC);
                    D_00651B30 = 0;
                    D_00651B38 = 0;
                }
            }
        } else if (sys_padTrig[0] & 0x20) {
            if (D_00651B28 != 0) {
                SNDDRV_StartSound(0xFE);
                D_00591C44 = 3;
                D_00651B2C = 0;
            }
        }
        tmp = D_0064FB00[D_00651B38 + D_00651B30];
        if (D_00651720[D_00651B38 + D_00651B30] == -1) {
            D_00651B60 = KYOKA_GLB->count[tmp];
        } else {
            D_00651B60 = 1;
        }
        if (KYOKA_GLB->item[tmp].kind == 1) {
            func_0056F188(tmp);
        } else {
            D_00651B8E = -1;
        }
    } else if (D_00591C44 == 2) {
        tmp = sys_padRepeat[0];
        amount = D_00651B48;
        if ((tmp & 0x1000) || (sys_padTrig[0] & 0x1000)) {
            amount++;
            if (amount <= D_00651B4C) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = amount;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 10);
                prim->unk8 |= 1;
            } else if (sys_padTrig[0] & 0x1000) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = 1;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 10);
                prim->unk8 |= 1;
            }
        } else if ((tmp & 0x4000) || (sys_padTrig[0] & 0x4000)) {
            amount--;
            if (amount > 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = amount;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 11);
                prim->unk8 |= 1;
            } else if (sys_padTrig[0] & 0x4000) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = D_00651B4C;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 11);
                prim->unk8 |= 1;
            }
        } else if ((tmp & 0x2000) || (sys_padTrig[0] & 0x2000)) {
            amount += 10;
            if (amount <= D_00651B4C) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = amount;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 10);
                prim->unk8 |= 1;
            } else if (sys_padTrig[0] & 0x2000) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = D_00651B4C;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 10);
                prim->unk8 |= 1;
            }
        } else if ((sys_padTrig[0] & 0x8000) || (tmp & 0x8000)) {
            amount -= 10;
            if (amount > 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = amount;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 11);
                prim->unk8 |= 1;
            } else if (sys_padTrig[0] & 0x8000) {
                SNDDRV_StartSound(0xFC);
                D_00651B48 = 1;
                prim = B3D_Get2DDrawPrim(D_00591C48 + 11);
                prim->unk8 |= 1;
            }
        } else if (sys_padTrig[0] & 0x40) {
            if (amount != 0) {
                SNDDRV_StartSound(0xFD);
                D_00591C44 = 3;
                D_00651B2C = 1;
            }
        } else if (sys_padTrig[0] & 0x20) {
            D_00651B64 = 0;
            SNDDRV_StartSound(0xFE);
            D_00591C44 = 1;
        }
        D_00651B5C = D_00651B48 * D_00651B58;
    }

    if (D_00591C44 != 1) {
        win->unk16 = 50;
    } else if (D_00651B34 != 0) {
        blink = win->unk16;
        blink += B3D_GetVSyncInterval();
        if (blink <= 100) {
            win->unk16 = blink;
        } else {
            win->unk16 = 100;
            D_00651B34 = 0;
        }
    } else {
        blink = win->unk16;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            win->unk16 = 0;
            D_00651B34 = 1;
        } else {
            win->unk16 = blink;
        }
    }

    win->unk10 = D_00651B30 * 24 + 40;
    if (win->unk17 != 0) {
        win->unk1C = D_00651B24 * (f32)D_00651B38;
        limit = (f32)(win->unk22 - 8);
        if (limit < win->unk1C + win->unk18) {
            win->unk1C = limit - win->unk18;
        }
    }

    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(D_00591C6C);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(1);
        FSF_SetPriority((u16)D_00591C4C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_MoveFocus(1, 30.0f, 9.0f);
        FSF_Print("%s", D_00591C58[D_00651B44]);
        if (D_00651B54 != 0 && D_00651B44 == 0) {
            FSF_MoveFocus(1, 97.0f, 9.0f);
            /* "<CL=$5ed991>(triangle)</CL> button(colon)Weapon Shape" */
            FSF_Print("<CL=$5ed991>\201\242</CL> button\201FWeapon Shape");
        }
        for (i = 0; i < D_00651B3C; i++) {
            grayed = D_00651318[D_00651B38 + i];
            FSF_SetFont(1);
            y = (f32)(i * 24 + 42);
            FSF_MoveFocus(1, 29.0f, y);
            FSF_Print("%s%s</CL>", colorTag[grayed], &KYOKA_GLB->item[D_0064FB00[D_00651B38 + i]]);
            FSF_MoveFocus(1, 199.0f, y);
            if (D_00651B44 == 1 && D_00651318[D_00651B38 + i] == 1) {
                FSF_SetFont(1);
                FSF_Print("%s%s</CL>", colorTag[grayed], D_00591C68);
            } else {
                FSF_SetFont(0);
                FSF_Print("%s%5d</CL>", colorTag[grayed], D_00650308[D_00651B38 + i]);
            }
        }
        if ((D_00591C44 == 2 || D_00591C44 == 3) && D_00651B64 != 0) {
            FSF_SetFont(0);
            FSF_MoveFocus(1, 252.0f, (f32)(D_00651B30 * 24 + 39));
            FSF_Print("%2d", D_00651B48);
            FSF_SetFont(1);
            FSF_MoveFocus(1, 273.0f, (f32)(D_00651B30 * 24 + 42));
        }
        if (D_00591C44 == 2) {
            for (i = 0; i < 4; i++) {
                s32 id = i + 8;

                prim = B3D_Get2DDrawPrim(D_00591C48 + id);
                cursorY = D_00651B30 * 24 + 31;
                prim->y = (f32)(win->unk6 + cursorY + (prim->unk30 + 31) * (i % 2));
                if (i < 2) {
                    prim->unk8 |= 1;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                s32 id = i + 8;

                prim = B3D_Get2DDrawPrim(D_00591C48 + id);
                prim->unk8 &= ~1;
            }
        }
        for (i = 0; i < 8; i++) {
            prim = B3D_Get2DDrawPrim(D_00591C48 + i);
            if (i >= D_00651B3C) {
                prim->unk8 &= ~1;
            } else {
                prim->color.r = win->unk1 * 0xFF / 100;
                prim->color.g = win->unk1 * 0xFF / 100;
                prim->color.b = win->unk1 * 0xFF / 100;
                tmp = D_0064FB00[D_00651B38 + i];
                if (KYOKA_GLB->item[tmp].icon == 0xFF) {
                    prim->unk8 &= ~1;
                } else {
                    prim->unk28 = win_texHList[win_texHIdxList[KYOKA_GLB->item[tmp].icon + 12]];
                    prim->unk8 |= 1;
                }
            }
        }
    }

    win = (TmapWinWork *)D_00591C38->state;
    ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
    FSF_SetCanning(0);
    FSF_ChangeCamera(win->unk2C);
    FSF_SetPriority((u16)D_00591C4C + 4);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 5.0f, 11.0f);
    FSF_Print("<CL=$dcd685ff>%s</CL>", D_00591C58[2]);
    FSF_SetFont(0);
    FSF_FlagOn(0x8000);
    FSF_MoveFocus(1, 57.0f, 4.0f);
    FSF_Print("%6d", D_00651B5C);
    FSF_SetFont(1);
    FSF_FlagOff(0x8000);
    FSF_MoveFocus(1, 172.0f, 11.0f);
    FSF_Print("<CL=$dcd685ff>Ct</CL>");

    win = (TmapWinWork *)D_00591C3C->state;
    ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
    FSF_SetCanning(0);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
    FSF_ChangeCamera(win->unk2C);
    FSF_SetFont(1);
    FSF_SetPriority((u16)D_00591C4C + 4);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 5.0f, 11.0f);
    FSF_Print("<CL=$dcd685ff>%s</CL>", D_00591C58[3]);
    FSF_SetFont(0);
    FSF_FlagOn(0x8000);
    FSF_MoveFocus(1, 129.0f, 4.0f);
    FSF_Print("%2d", D_00651B60);
    FSF_SetFont(1);
    FSF_FlagOff(0x8000);
    FSF_MoveFocus(1, 172.0f, 11.0f);

    if (D_00651B54 != 0) {
        if (D_00651B8E != -1) {
            win = (TmapWinWork *)D_00591C40->state;
            win->unk3 = 1;
            ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
            FSF_SetCanning(D_00591C6C);
            FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
            FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
            FSF_ChangeCamera(win->unk2C);
            FSF_SetFont(1);
            FSF_SetPriority((u16)D_00591C4C + 4);
            for (i = 0; i < 6; i++) {
                if (D_00651B68[i] == -1) {
                    return;
                }
                if (D_00651B80[i] != -1) {
                    FSF_MoveFocus(1, 6.0f, (f32)(i * 24 + 9));
                    FSF_Print("<CL=$ffffff>%s</CL>", &KYOKA_GLB->ms[D_00651B68[i]]);
                    FSF_MoveFocus(1, 128.0f, (f32)(i * 24 + 9));
                    equipped = D_00651B80[i];
                    value = (s16)D_00651B8C;
                    if (equipped < value) {
                        /* "%3d(arrow)<CL=$6bcaf2>%3d</CL>" */
                        FSF_Print("%3d\201\250<CL=$6bcaf2>%3d</CL>", equipped, value);
                    } else if (value < equipped) {
                        FSF_Print("%3d\201\250<CL=$e91c24>%3d</CL>", equipped, value);
                    } else {
                        FSF_Print("%3d\201\250%3d", equipped, value);
                    }
                } else {
                    FSF_MoveFocus(1, 6.0f, (f32)(i * 24 + 9));
                    FSF_Print("<CL=$848484>%s</CL>", &KYOKA_GLB->ms[D_00651B68[i]]);
                    FSF_MoveFocus(1, 128.0f, (f32)(i * 24 + 9));
                    FSF_Print("<CL=$848484>No equip</CL>");
                }
            }
        } else {
            win = (TmapWinWork *)D_00591C40->state;
            win->unk3 = 0;
        }
    }
}
