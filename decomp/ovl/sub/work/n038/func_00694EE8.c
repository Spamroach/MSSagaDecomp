#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRecB90 { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; s32 unk8; } GlbRecB90;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbRec1880 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 unkF; s32 unk10; u16 unk14[6]; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u16 unk76; } GlbRec1880;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
typedef struct GlbRec22FC { u8 unk0; u8 pad1[0x1D]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbRec22FC;
typedef struct GlbRecBC94 { u8 unk0; u8 unk1; u8 unk2; u8 unk3[2]; u8 unk5; } GlbRecBC94;
typedef struct GlbRecBFA8 { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; s32 unk10; u8 unk14; u8 pad15; u16 unk16; u16 unk18; u8 unk1A; u8 unk1B; u8 unk1C; u8 pad1D[3]; } GlbRecBFA8;
typedef struct GlbRecF6A8 { u8 unk0; u8 unk1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbRecF6A8;
typedef struct GlbRec116D8 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; } GlbRec116D8;
typedef struct GlbRec12024 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; u8 unk22; } GlbRec12024;
typedef struct GlbRec12F60 { u16 unk0; u16 unk2; s32 unk4; u8 unk8; u8 pad9; u16 unkA; s32 unkC; } GlbRec12F60;
typedef struct GlbRec12FB0 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; u8 unk10; u8 unk11; u8 unk12; u8 unk13; } GlbRec12FB0;
typedef struct GlbRec144C8 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 padF; u16 unk10[6]; u16 unk1C[28]; u16 unk54[14]; } GlbRec144C8;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x12]; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
typedef struct SelectCharaWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; u8 unk4; s8 zeneiNum; s8 koeiNum; s8 cursor; u8 mode; u8 charaNo; u8 target; s8 disabled[6]; s8 selected[6]; u8 pad17; s32 unk18; s32 unk1C; u16 itemNo; u8 pad22[2]; s32 result; s32 camera; } SelectCharaWinWork;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
typedef struct WinNoUvwh { s16 tex; u16 u; u16 v; u16 w; u16 h; } WinNoUvwh;
extern void WIN_CursorAnim(s32 primId, B3dRGBA *colors, s32 frame, s32 alpha);
typedef struct SelectCharaWinPos { s16 x; s16 y; } SelectCharaWinPos;
extern WinNoUvwh D_006A8748[];
extern u8 D_006A8888[];
extern u8 D_006A8798[];
extern u8 D_006A8808[];
extern u8 D_006A8868[];
extern SelectCharaWinPos D_006A8898[];
extern s32 SubWinNaibu_SelectItemTaishoChk(u16 itemNo, u8 targetNo);
extern s32 SubWinNaibu_SelectTechTaishoChk(u8 userNo, u16 techNo, u8 targetNo);
extern s32 Naibu_GetMsJyotaiIjyo(u8 no, s8 *dst);
extern s32 Naibu_GetCharJyotaiIjyo(u8 no, s8 *dst);
extern void ComonNaibu_GetMsParam(u16 msNo, s32 *out, s8 kind);
extern void func_00694E00(s32 rows);
extern void SUBGAMEN_SelectCharaWinReset(void);
/* code */
/* Character select window task: marks which party members the item/skill can target, handles the cursor and confirm/cancel, and draws one row per member (MS name, pilot name, status, HP, TP) with the selection highlights. */
void func_00694EE8(Task *task)
{
    WinDrawParam param;
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 msParam[8];
    SelectCharaWinWork *work;
    s32 total;
    s32 count;
    s32 i;
    s32 bright;
    s32 oldCamera;
    s32 offset;
    s32 offset2;
    B3d2DDrawPrim *prim;
    B3d2DQuadPrim *quad;

    work = (SelectCharaWinWork *)task->state;
    count = 0;
    total = work->zeneiNum + work->koeiNum;
    if (work->mode < 2) {
        for (i = 0; i < total; i++) {
            work->disabled[i] = SubWinNaibu_SelectItemTaishoChk(work->itemNo, i);
            if (work->disabled[i] == 0) {
                count++;
            }
        }
    } else {
        for (i = 0; i < total; i++) {
            work->disabled[i] = SubWinNaibu_SelectTechTaishoChk(work->charaNo, work->itemNo, i);
            if (work->disabled[i] == 0) {
                count++;
            }
        }
    }

    switch (work->state) {
    case 0:
        func_00694E00(total);
        work->state = 1;
        break;
    case 2:
        break;
    case 1:
        if ((u32)(work->target - 2) < 2) {
            if ((sys_padRepeat[0] & 0x1000) && work->unk1C == 0) {
                if (work->cursor != 0 || (sys_padTrig[0] & 0x1000)) {
                    if (total >= 2 && count != 0) {
                        work->cursor = (work->cursor + total - 1) % total;
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if ((sys_padRepeat[0] & 0x4000) && work->unk1C == 0) {
                if (work->cursor != total - 1 || (sys_padTrig[0] & 0x4000)) {
                    if (total >= 2 && count != 0) {
                        work->cursor = (work->cursor + 1) % total;
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padTrig[0] & 0x20) {
                work->state = 2;
                work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                if (count == 0) {
                    work->state = 2;
                    work->result = 2;
                    SNDDRV_StartSound(0xFD);
                } else if (work->disabled[work->cursor] == 0) {
                    work->unk4 = 0;
                    work->state = 2;
                    work->result = 1;
                    work->unk1C = 1;
                    work->selected[0] = work->cursor;
                    SNDDRV_StartSound(0x124);
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else {
            if (sys_padTrig[0] & 0x20) {
                work->state = 2;
                work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                if (count == 0) {
                    work->state = 2;
                    work->result = 2;
                } else {
                    work->result = 1;
                    work->state = 2;
                    work->unk1C = 1;
                    work->unk4 = 0;
                    for (i = 0; i < total; i++) {
                        work->selected[i] = work->disabled[i];
                    }
                    SNDDRV_StartSound(0x124);
                }
            }
        }
        break;
    }

    if (work->unk18 == 1) {
        if ((s8)work->unk2 > 0) {
            work->unk2--;
        }
        work->unk3 = 0x20;
    } else {
        if ((s8)work->unk2 < 4) {
            work->unk2++;
        }
        work->unk3 = ((s8)work->unk3 + 1) % 64;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectCharaWinReset();
        return;
    }

    bright = (s8)work->unk2 * 127 / 4 + 0x80;
    param.unk4 = 0xB;
    param.unk8 = D_006A8898[(s8)work->mode].x;
    param.unk10 = 0x150;
    param.unk14 = 0x28;
    param.unk18 = bright;
    param.unk1C = 0xFF;
    param.unk20 = 0x9E;
    param.unk24 = D_006A8798;
    param.unk28 = (s32)D_006A8808;
    param.unk2C = (s32)D_006A8868;
    param.unk30 = 0;
    param.unk34 = (s32)D_006A8748;
    param.unk38 = D_006A8888;
    for (i = 0; i < total; i++) {
        if (Naibu_GetMsJyotaiIjyo(i, msJyotai) >= 2) {
            PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::MS JYOTAI OVER");
        }
        if (Naibu_GetCharJyotaiIjyo(i, charJyotai) >= 2) {
            PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::CHARA JYOTAI OVER");
        }
        param.unk0 = i * 0xB + 0x540;
        param.unkC = D_006A8898[(s8)work->mode].y + i * 0x2A;
        WIN_Draw(&param);
        FSF_SetDispArea(param.unk8, param.unkC, 0x150, 0x28, 0);
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority(0xA0);
        oldCamera = FSF_ChangeCamera(work->camera);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0, msParam, 0);
        FSF_MoveFocus(1, 46.0f, 4.0f);
        FSF_SetFontColor(bright, bright, bright, 0xFF);
        FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_MoveFocus(1, 46.0f, 24.0f);
        FSF_SetFontColor(bright * 0x6D / 255, bright * 0xCF / 255, bright * 0xF6 / 255, 0xFF);
        FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_MoveFocus(1, 173.0f, 4.0f);
        if (msJyotai[0] == -1) {
            FSF_SetFontColor(bright * 0x7A / 255, bright * 0xD4 / 255, bright * 0x7B / 255, 0xFF);
            FSF_Print("\202\147\202\157"); /* "HP" (full width) */
        } else if (msJyotai[0] == 0) {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Acid");
        } else {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Immobile  ");
        }
        FSF_SetFontColor(bright, bright, bright, 0xFF);
        FSF_SetRegion(0xF1, 0x1E, 1);
        FSF_MoveFocus(1, 241.0f, 4.0f);
        FSF_PrintNum(msParam[0], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_MoveFocus(1, 281.0f, 4.0f);
        FSF_Print("/");
        FSF_SetRegion(0x129, 0x1E, 1);
        FSF_MoveFocus(1, 297.0f, 4.0f);
        FSF_PrintNum(msParam[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_MoveFocus(1, 173.0f, 24.0f);
        if (charJyotai[0] == -1) {
            FSF_SetFontColor(bright * 0x78 / 255, bright * 0xAD / 255, bright * 0xC9 / 255, 0xFF);
            FSF_Print("\202\163\202\157"); /* "TP" (full width) */
        } else if (charJyotai[0] == 4) {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Hurt");
        } else {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Hurt+");
        }
        FSF_SetFontColor(bright, bright, bright, 0xFF);
        FSF_SetRegion(0xF1, 0x1E, 1);
        FSF_MoveFocus(1, 241.0f, 24.0f);
        FSF_PrintNum((s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk2, 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_MoveFocus(1, 281.0f, 24.0f);
        FSF_Print("/");
        FSF_SetRegion(0x129, 0x1E, 1);
        FSF_MoveFocus(1, 297.0f, 24.0f);
        FSF_PrintNum((s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk14[0], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_ChangeCamera(oldCamera);
    }

    for (i = 0; i < 6; i++) {
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
        quad->unk8 &= ~1;
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
        quad->unk8 &= ~1;
    }
    if (work->unk1C != 0) {
        for (i = 0; i < total; i++) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
            offset = (s8)work->unk4 * 0x12 - 0x75;
            quad->x[3] = quad->x[0] = D_006A8898[(s8)work->mode].x - offset;
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
            offset2 = (s8)work->unk4 * 0x12 + 0x106;
            quad->x[2] = quad->x[1] = D_006A8898[(s8)work->mode].x + offset2;
        }
        if ((u32)(work->target - 2) < 2) {
            for (i = 0; i < total; i++) {
                if (i == work->selected[0]) {
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
                    quad->unk8 |= 1;
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
                    quad->unk8 |= 1;
                }
            }
        } else {
            for (i = 0; i < total; i++) {
                if (work->selected[i] == 0) {
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
                    quad->unk8 |= 1;
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
                    quad->unk8 |= 1;
                }
            }
        }
        work->unk4++;
    }
    if (count == 0 || work->unk1C == 1) {
        for (i = 0; i < total; i++) {
            prim = B3D_Get2DDrawPrim(i * 0xB + 0x546);
            prim->unk8 &= ~1;
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x548);
            quad->unk8 &= ~1;
        }
    } else if ((u32)(work->target - 2) < 2) {
        for (i = 0; i < total; i++) {
            WIN_CursorAnim(i * 0xB + 0x546, (B3dRGBA *)D_006A8808, (s8)work->unk3, bright);
            if (i != work->cursor) {
                prim = B3D_Get2DDrawPrim(i * 0xB + 0x546);
                prim->unk8 &= ~1;
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x548);
                quad->unk8 &= ~1;
            }
        }
    } else {
        for (i = 0; i < total; i++) {
            WIN_CursorAnim(i * 0xB + 0x546, (B3dRGBA *)D_006A8808, (s8)work->unk3, bright);
            if (work->disabled[i] != 0) {
                prim = B3D_Get2DDrawPrim(i * 0xB + 0x546);
                prim->unk8 &= ~1;
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x548);
                quad->unk8 &= ~1;
            }
        }
    }
    if ((s8)work->unk4 == 5) {
        work->unk1C = 0;
    }
}
