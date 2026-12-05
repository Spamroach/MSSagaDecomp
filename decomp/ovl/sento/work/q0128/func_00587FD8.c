#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntZeneiWinGauge { u16 unk0; u16 unk2; u16 unk4; u16 unk6; } SntZeneiWinGauge;
extern SnttekiwIcon D_005C8CFA[];
extern SntZeneiWinGauge D_005C90F8;
extern f32 func_00589358(s32 frame);
extern f32 func_005893A8(s32 frame);
extern void func_005893F8(s32 prim, s32 value, s32 digits);
/* The table at 0x005C9038 is named sdata_005C9038 here (not D_005C9038 as elsewhere): gcse numbers the registers
   that hold the hoisted %hi() of the five window tables in the order of a hash of the symbol NAME, and the global
   allocator breaks priority ties by that number. With the name D_005C9038 the %hi values of 0x005C9038 and
   0x005C9228 land in $s3/$s2 instead of $s2/$s3 (8 instruction words); the original names are unknown. */
extern u8 sdata_005C9038[];
/* code */
/* Vanguard window per-frame update and draw: animates each member's HP/TP/charge counters, draws the panels with status icons and names, and slides in the relief (koei) panel, swapping it into the member slot when the slide ends. */
void func_00587FD8(SntZeneiWinWork *work)
{
    WinDrawParam param;
    SntZeneiWinChara *chara;
    s32 bright;
    u8 alpha;
    s32 stat;
    s32 dim;
    s32 dark;
    s32 i;
    s32 color;
    SntZeneiWinKoei *koei;
    B3d2DDrawPrim *prim;
    B3d2DDrawPrim *panel;
    SnttekiwIcon *icon;
    s8 *status;
    s32 camera;
    s32 mark;
    s32 numPrim;
    s32 found;
    s32 j;
    s32 n;
    s32 idx;
    s32 k;
    s32 low;
    s32 high;
    s32 id;
    u8 state;

    bright = work->unk10 * 127 / 4 + 0x80;
    dim = bright / 3;
    dark = bright / 3;
    stat = Sento_GetSentoStat();
    for (i = 0; i < work->num; i++) {
        chara = &work->chara[i];
        if (chara->state == 0) {
            if (chara->unk14 < 0) {
                chara->unk14++;
            } else {
                chara->state = 1;
            }
        }
        state = chara->state;
        if (state == 0 || state == 4) {
            continue;
        }
        if (state < 2) {
            chara->unk14 = 8;
        } else if (state == 3) {
            chara->state = 4;
            chara->unk14 = 0;
        }
        if (chara->state == 4) {
            continue;
        }
        if (chara->state == 2 && work->unkC < 20) {
            work->unkC++;
        }
        if (chara->unk2A > 0) {
            chara->unk28 += chara->unk24;
            if (chara->unk28 >= chara->unk22) {
                chara->unk28 -= chara->unk22;
                chara->nowHp += chara->unk2C * (chara->unk26 + 1);
            } else {
                chara->nowHp += chara->unk2C * chara->unk26;
            }
            chara->unk2A--;
            if (chara->unk2C > 0) {
                low = chara->unk3A;
                high = chara->nowHp;
            } else {
                high = chara->unk3A;
                low = chara->nowHp;
            }
            if (low < high) {
                chara->nowHp = chara->unk3A;
                chara->unk2A = 0;
            }
        }
        if (chara->unk36 > 0) {
            chara->unk34 += chara->unk30;
            if (chara->unk34 >= chara->unk2E) {
                chara->unk34 -= chara->unk2E;
                chara->nowTp += chara->unk38 * (chara->unk32 + 1);
            } else {
                chara->nowTp += chara->unk38 * chara->unk32;
            }
            chara->unk36--;
            if (chara->unk38 > 0) {
                low = chara->unk3C;
                high = chara->nowTp;
            } else {
                high = chara->unk3C;
                low = chara->nowTp;
            }
            if (low < high) {
                chara->nowTp = chara->unk3C;
                chara->unk36 = 0;
            }
        }
        if ((s8)chara->unk48 > 0) {
            if (chara->nowCharge < chara->maxCharge) {
                chara->nowCharge++;
            }
        } else if ((s8)chara->unk48 < 0) {
            if (chara->nowCharge > 0) {
                chara->nowCharge--;
            }
        }
        alpha = chara->unk14 * 255 / 8;
        if (stat == 0) {
            if (work->unk1 == i || work->chara[i].unkF == 1) {
                color = bright;
            } else if (chara->nowHp == 0) {
                color = dark;
            } else {
                color = dim;
                for (k = 0; k < 6 && chara->msStatus[k] != -1; k++) {
                    if (chara->msStatus[k] == 4) {
                        color = dark;
                        break;
                    }
                }
            }
        } else {
            if (chara->nowHp == 0) {
                color = dark;
            } else {
                color = bright;
                for (k = 0; k < 6 && chara->msStatus[k] != -1; k++) {
                    if (chara->msStatus[k] == 4) {
                        color = dark;
                        break;
                    }
                }
            }
        }
        if (work->kotaiId == i) {
            chara->y = func_00589358(work->unkC);
            alpha = ~(work->unkC * 255 / 20);
        }
        param.unk0 = chara->prim;
        param.unk4 = 0x35;
        param.unk8 = chara->x;
        param.unkC = chara->y;
        param.unk10 = 0xA6;
        param.unk14 = 0x52;
        param.unk18 = color;
        param.unk1C = alpha;
        param.unk20 = 0x8A;
        param.unk24 = D_005C8DE0;
        param.unk28 = (s32)D_005C8E70;
        param.unk2C = (s32)sdata_005C9038;
        param.unk30 = 0;
        param.unk38 = D_005C9228;
        param.unk34 = (s32)D_005C8CC8;
        WIN_Draw(&param);
        found = 0;
        for (k = 0; k < 6 && chara->msStatus[k] != -1; k++) {
            if (chara->msStatus[k] == 2) {
                found = 1;
                break;
            }
        }
        if (!found) {
            panel = B3D_Get2DDrawPrim(chara->prim + 0x20);
            panel->unk8 &= ~1;
        }
        if (work->chara[i].unkF == 0) {
            for (j = 0; j < 8; j++) {
                prim = B3D_Get2DDrawPrim(chara->prim + 0x2D + j);
                prim->unk8 &= ~1;
            }
        }
        status = chara->charaStatus;
        for (j = 0; j < 4; j++) {
            prim = B3D_Get2DDrawPrim(chara->prim + 0x1B + j);
            if (status[j] == -1) {
                prim->unk8 &= ~1;
            } else {
                icon = &D_005C8CFA[status[j]];
                prim->unk28 = win_texHList[icon->tex];
                prim->unk2A = icon->u;
                prim->unk2C = icon->v;
                prim->unk2E = icon->w;
                prim->unk30 = icon->h;
                prim->unk8 |= 1;
            }
        }
        for (j = chara->nowCharge; j < 10; j++) {
            prim = B3D_Get2DDrawPrim(chara->prim + 0xE + j);
            prim->unk8 &= ~1;
        }
        func_005893F8(chara->prim + 0x22, chara->nowHp, 4);
        numPrim = chara->prim + 0x22;
        if (Naibu_GetMaxHp(i) / 3 >= chara->nowHp && chara->nowHp > 0) {
            prim = B3D_Get2DDrawPrim(chara->prim + 0x21);
            prim->color.r = color;
            prim->color.g = color * 128 / 255;
            prim->color.b = 0;
            WINCMN_GetKetasu(chara->nowHp);
            for (n = 0; n < 4; n++) {
                prim = B3D_Get2DDrawPrim(n + numPrim);
                prim->color.r = color;
                prim->color.g = color * 128 / 255;
                prim->color.b = 0;
            }
        } else if (chara->nowHp == 0) {
            prim = B3D_Get2DDrawPrim(chara->prim + 0x21);
            prim->color.r = color * 128 / 255;
            prim->color.g = color * 128 / 255;
            prim->color.b = color * 128 / 255;
            WINCMN_GetKetasu(chara->nowHp);
            for (n = 0; n < 4; n++) {
                prim = B3D_Get2DDrawPrim(n + numPrim);
                prim->color.r = color * 128 / 255;
                prim->color.g = color * 128 / 255;
                prim->color.b = color * 128 / 255;
            }
        }
        if (work->kotaiId == -1) {
            prim = B3D_Get2DDrawPrim(chara->prim + 0xC);
            if (chara->nowHp != 0) {
                u8 *party = (u8 *)0x01FDDB89;

                prim->unk28 = win_texHList[party[i]];
            } else {
                u8 *party = (u8 *)0x01FDDB89;

                prim->unk28 = win_texHList[party[i] + 6];
            }
        }
        func_005893F8(chara->prim + 0x27, chara->nowTp, 3);
        func_005893F8(chara->prim + 0x2A, chara->nowCharge, 2);
        prim = B3D_Get2DDrawPrim(chara->prim + 0x2A);
        if (chara->nowCharge >= 10) {
            prim->unk32 = 0x12;
        } else {
            prim->unk32 = 0x17;
        }
        if ((s8)chara->unk48 <= 0) {
            prim = B3D_Get2DDrawPrim(chara->prim + 0x18);
            prim->unk8 &= ~1;
        }
        if ((s8)chara->unk48 > 0) {
            SntZeneiWinGauge *gauge = &D_005C90F8;
            s32 pos;

            prim = B3D_Get2DDrawPrim(chara->prim + 0x18);
            prim->unk8 |= 1;
            pos = chara->nowCharge * 8 - 0x5B;
            prim->unk32 = -(gauge->unk6 + pos);
            chara->unk48--;
        } else if ((s8)chara->unk48 < 0) {
            chara->unk48++;
        }
        mark = -1;
        status = chara->charaStatus;
        for (j = 0; j < 4; j++) {
            if (status[j] == 2) {
                mark = 2;
                break;
            }
            if (status[j] == 1) {
                mark = 1;
            } else if (status[j] == 0) {
                if (mark != 1) {
                    mark = 0;
                }
            }
        }
        {
            s16 no = chara->prim;

            prim = B3D_Get2DDrawPrim(no + 0x1F);
        }
        if (mark != -1) {
            icon = &D_005C8CFA[mark];
            prim->unk28 = win_texHList[icon->tex];
            prim->unk2A = icon->u;
            prim->unk2C = icon->v;
            prim->unk2E = icon->w;
            prim->unk30 = icon->h;
            prim->unk8 |= 1;
            FSF_SetDispArea(chara->x, chara->y, 0xA6, 0x14, 0);
            FSF_SetFont(1);
            FSF_SetCanning(-1);
            FSF_SetPriority(0x8B);
            camera = FSF_ChangeCamera(work->unk140);
            FSF_SetFontColor(color, color, color, alpha);
            FSF_SetFont(1);
            FSF_MoveFocus(0, chara->x + 24.0f, chara->y + 2.0f);
            FSF_Print(sntwin_chStatusStr[mark]);
            FSF_ChangeCamera(camera);
            prim = B3D_Get2DDrawPrim(chara->prim + 0xC);
            prim->color.r = 0xFA;
            prim->color.g = 0x49;
            prim->color.b = 0x3F;
        } else {
            prim->unk8 &= ~1;
            FSF_SetDispArea(chara->x, chara->y, 0xA6, 0x14, 0);
            FSF_SetFont(1);
            FSF_SetCanning(-1);
            FSF_SetPriority(0x8B);
            camera = FSF_ChangeCamera(work->unk140);
            FSF_SetFontColor(color, color, color, alpha);
            FSF_SetFont(1);
            FSF_MoveFocus(0, chara->x + 3.0f, chara->y + 2.0f);
            FSF_Print(chara->name);
            FSF_ChangeCamera(camera);
        }
    }
    if (work->kotaiId != -1) {
        koei = &work->koei;
        koei->y = func_005893A8(work->unkC);
        param.unk0 = koei->prim;
        param.unk4 = 0x35;
        param.unk8 = koei->x;
        param.unkC = koei->y;
        param.unk10 = 0xA6;
        param.unk14 = 0x52;
        param.unk18 = dim;
        param.unk1C = work->unkC * 255 / 20;
        param.unk20 = 0x94;
        param.unk24 = D_005C8DE0;
        param.unk28 = (s32)D_005C8E70;
        param.unk2C = (s32)sdata_005C9038;
        param.unk30 = 0;
        param.unk38 = D_005C9228;
        param.unk34 = (s32)D_005C8CC8;
        WIN_Draw(&param);
        for (j = 0; j < 8; j++) {
            prim = B3D_Get2DDrawPrim(koei->prim + 0x2D + j);
            prim->unk8 &= ~1;
        }
        mark = -1;
        for (j = 0, status = koei->charaStatus; j < 4; j++) {
            if (status[j] == 2) {
                mark = 2;
                break;
            }
            if (status[j] == 1) {
                mark = 1;
            } else if (status[j] == 0) {
                if (mark != 1) {
                    mark = 0;
                }
            }
        }
        prim = B3D_Get2DDrawPrim(koei->prim + 0x1F);
        if (mark != -1) {
            icon = &D_005C8CFA[mark];
            prim->unk28 = win_texHList[icon->tex];
            prim->unk2A = icon->u;
            prim->unk2C = icon->v;
            prim->unk2E = icon->w;
            prim->unk30 = icon->h;
            prim->unk8 |= 1;
            FSF_SetDispArea(koei->x, koei->y, 0xA6, 0x14, 0);
            FSF_SetFont(1);
            FSF_SetCanning(-1);
            FSF_SetPriority(0x95);
            camera = FSF_ChangeCamera(work->unk140);
            FSF_SetFontColor(dim, dim, dim, work->unkC * 255 / 20);
            FSF_SetFont(1);
            FSF_MoveFocus(0, koei->x + 24.0f, koei->y + 2.0f);
            FSF_Print(sntwin_chStatusStr[mark]);
            FSF_ChangeCamera(camera);
            prim = B3D_Get2DDrawPrim(koei->prim + 0xC);
            prim->color.r = 0xFA;
            prim->color.g = 0x49;
            prim->color.b = 0x3F;
        } else {
            prim->unk8 &= ~1;
            FSF_SetDispArea(koei->x, koei->y, 0xA6, 0x14, 0);
            FSF_SetFont(1);
            FSF_SetCanning(-1);
            FSF_SetPriority(0x95);
            FSF_SetFontColor(dim, dim, dim, work->unkC * 255 / 20);
            camera = FSF_ChangeCamera(work->unk140);
            FSF_MoveFocus(0, koei->x + 3.0f, koei->y + 2.0f);
            FSF_Print(koei->name);
            FSF_ChangeCamera(camera);
        }
        for (j = 0; j < 4; j++) {
            prim = B3D_Get2DDrawPrim(koei->prim + 0x1B + j);
            if (status[j] == -1) {
                prim->unk8 &= ~1;
            } else {
                icon = &D_005C8CFA[status[j]];
                prim->unk28 = win_texHList[icon->tex];
                prim->unk2A = icon->u;
                prim->unk2C = icon->v;
                prim->unk2E = icon->w;
                prim->unk30 = icon->h;
            }
        }
        for (j = koei->nowCharge; j < 10; j++) {
            prim = B3D_Get2DDrawPrim(koei->prim + 0xE + j);
            prim->unk8 &= ~1;
        }
        prim = B3D_Get2DDrawPrim(koei->prim + 0x18);
        prim->unk8 &= ~1;
        found = 0;
        for (k = 0; k < 6 && koei->msStatus[k] != -1; k++) {
            if (koei->msStatus[k] == 2) {
                found = 1;
                break;
            }
        }
        if (!found) {
            panel = B3D_Get2DDrawPrim(koei->prim + 0x20);
            panel->unk8 &= ~1;
        }
        func_005893F8(koei->prim + 0x22, koei->nowHp, 4);
        func_005893F8(koei->prim + 0x27, koei->nowTp, 3);
        prim = B3D_Get2DDrawPrim(koei->prim + 0x2A);
        if (koei->nowCharge >= 10) {
            prim->unk32 = 0x12;
        } else {
            prim->unk32 = 0x17;
        }
        func_005893F8(work->koei.prim + 0x2A, work->koei.nowCharge, 2);
        if (work->unkC == 20) {
            koei = &work->koei;
            chara = &work->chara[work->kotaiId];
            {
                s16 tmp = chara->prim;

                chara->prim = koei->prim;
                koei->prim = tmp;
            }
            chara->x = koei->x;
            chara->y = koei->y;
            id = koei->prim;
            for (idx = 0, j = 0; j < 0x35; j++) {
                switch (D_005C9228[idx++]) {
                case 1:
                case 3:
                    panel = B3D_Get2DDrawPrim(id++);
                    panel->unk8 &= ~1;
                    break;
                case 0:
                case 2:
                    prim = B3D_Get2DDrawPrim(id++);
                    prim->unk8 &= ~1;
                    break;
                }
            }
            strcpy(chara->name, koei->name);
            chara->nowHp = koei->nowHp;
            chara->maxHp = koei->maxHp;
            chara->nowTp = koei->nowTp;
            chara->maxTp = koei->maxTp;
            chara->nowCharge = koei->nowCharge;
            chara->maxCharge = koei->maxCharge;
            for (i = 0; i < 4; i++) {
                chara->charaStatus[i] = koei->charaStatus[i];
            }
            for (i = 0; i < 6; i++) {
                chara->msStatus[i] = koei->msStatus[i];
            }
            chara->state = 1;
            SNTKOEIW_UpdateCharaData(koei->charaNo);
            SNTSTW_UpdateStatus2(work->kotaiId);
            work->kotaiId = -1;
        }
    }
}
