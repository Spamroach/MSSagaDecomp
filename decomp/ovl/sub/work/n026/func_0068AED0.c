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
typedef struct CharaPanelWork { u8 state; s8 unk1; s8 unk2; u8 zeneiNum; u8 koeiNum; u8 unk5; u8 selChara; u8 pad7; u16 zeneiPrim[3]; u16 koeiPrim[3]; s32 unk14; s32 changeMode; s32 unk1C; s32 unk20; } CharaPanelWork;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
typedef struct WinNoUvwh { s16 tex; u16 u; u16 v; u16 w; u16 h; } WinNoUvwh;
extern void WINCMN_SetUVWH_NO(WinNoUvwh *table, s32 prim, s32 value, s32 digits);
extern void WINCMN_SetUVWH_NO_LeftShift(WinNoUvwh *table, s32 prim, s32 value, s32 digits);
extern void WIN_CursorAnim(s32 primId, B3dRGBA *colors, s32 frame, s32 alpha);
extern WinNoUvwh D_006A6F68[];
extern u8 D_006A7428[];
extern u8 D_006A7790[];
extern u8 D_006A7108[];
extern u8 D_006A7458[];
extern u8 D_006A73A8[];
extern u8 D_006A76F8[];
extern u8 D_006A7178[];
extern u8 D_006A74C8[];
extern u8 D_006A7408[];
extern u8 D_006A7770[];
extern B3dRGBA D_006A73E4[];
extern B3dRGBA D_006A7752[];
extern u32 glb_nextLvlExp[];
extern s32 Naibu_MsJyotaiChk(u8 no, s8 jyotai);
extern void ComonNaibu_GetMsParam(u16 msNo, s32 *out, s8 kind);
extern void SUBGAMEN_CharaPanelDrawInit(s32 unused, u16 prim, u8 type, u8 no);
extern void SUBGAMEN_CharaPanelReset(void);
extern void func_0068BED8(u8 no, s32 prim);
/* code */
/* Party panel task: member selection and the two-step member swap, then draws every front-row and back-row entry (pilot and MS name, HP/TP numbers, level, exp to the next level). */
void func_0068AED0(Task *task)
{
    WinDrawParam param;
    s32 msParam[8];
    CharaPanelWork *work;
    s32 i;
    s32 total;
    s32 bright;
    s32 color;
    s32 oldCamera;
    s32 prim;
    u8 old;
    B3d2DDrawPrim *p;
    B3d2DDrawPrim *primA;
    B3d2DDrawPrim *primB;
    s32 tmp;

    work = (CharaPanelWork *)task->state;
    switch (work->state) {
    case 0:
        for (i = 0; i < work->zeneiNum; i++) {
            SUBGAMEN_CharaPanelDrawInit(work->unk20, work->zeneiPrim[i], 0, i);
        }
        for (i = 0; i < work->koeiNum; i++) {
            SUBGAMEN_CharaPanelDrawInit(work->unk20, work->koeiPrim[i], 1, i + 3);
        }
        work->state = 1;
        break;
    case 1:
        if (work->changeMode != 0) {
            work->state = 3;
        }
        if (work->selChara != 0xFF) {
            total = work->zeneiNum + work->koeiNum;
            if (sys_padRepeat[0] & 0x1000) {
                if (work->selChara != 0 || (sys_padTrig[0] & 0x1000)) {
                    old = work->selChara;
                    work->selChara = (old + total - 1) % total;
                    if (old != work->selChara) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padRepeat[0] & 0x4000) {
                if (work->selChara != total - 1 || (sys_padTrig[0] & 0x4000)) {
                    old = work->selChara;
                    work->selChara = (old + 1) % total;
                    if (work->selChara != old) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            }
            if (sys_padTrig[0] & 0x20) {
                work->unk1C = 2;
                work->state = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->unk1C = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 3:
        if (work->selChara != 0xFF) {
            total = work->zeneiNum + work->koeiNum;
            if (sys_padRepeat[0] & 0x1000) {
                if (work->selChara != 0 || (sys_padTrig[0] & 0x1000)) {
                    old = work->selChara;
                    work->selChara = (old + total - 1) % total;
                    if (old != work->selChara) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padRepeat[0] & 0x4000) {
                if (work->selChara != total - 1 || (sys_padTrig[0] & 0x4000)) {
                    old = work->selChara;
                    work->selChara = (old + 1) % total;
                    if (work->selChara != old) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padTrig[0] & 0x20) {
                work->unk1C = 2;
                work->state = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->unk5 = work->selChara;
                work->selChara = (work->selChara + 1) % total;
                work->state = 4;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 4:
        total = work->zeneiNum + work->koeiNum;
        if (sys_padRepeat[0] & 0x1000) {
            old = work->selChara;
            work->selChara = (old + total - 1) % total;
            if (work->selChara == work->unk5) {
                work->selChara = (work->selChara + total - 1) % total;
            }
            if (!(sys_padTrig[0] & 0x1000)) {
                if (old < work->selChara) {
                    work->selChara = old;
                }
            }
            if (old != work->selChara) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            old = work->selChara;
            work->selChara = (old + 1) % total;
            if (work->selChara == work->unk5) {
                work->selChara = (work->selChara + 1) % total;
            }
            if (!(sys_padTrig[0] & 0x4000)) {
                if (work->selChara < old) {
                    work->selChara = old;
                }
            }
            if (old != work->selChara) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 0x20) {
            work->selChara = work->unk5;
            work->unk5 = 0xFF;
            work->state = 3;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            tmp = GLB_DATA->unkB89[work->selChara];
            GLB_DATA->unkB89[work->selChara] = GLB_DATA->unkB89[work->unk5];
            GLB_DATA->unkB89[work->unk5] = tmp;
            if (work->selChara < 3) {
                primA = B3D_Get2DDrawPrim(work->zeneiPrim[work->selChara] + 0x25);
            } else {
                primA = B3D_Get2DDrawPrim(work->koeiPrim[work->selChara - 3] + 0x26);
            }
            if (work->unk5 < 3) {
                primB = B3D_Get2DDrawPrim(work->zeneiPrim[work->unk5] + 0x25);
            } else {
                primB = B3D_Get2DDrawPrim(work->koeiPrim[work->unk5 - 3] + 0x26);
            }
            tmp = primA->unk28;
            primA->unk28 = primB->unk28;
            primB->unk28 = tmp;
            work->unk5 = 0xFF;
            work->state = 3;
            SNDDRV_StartSound(0xFD);
        }
        break;
    case 5:
        SUBGAMEN_CharaPanelReset();
        return;
    }

    if (work->unk14 == 1) {
        if (work->unk1 > 0) {
            work->unk1--;
        }
        work->unk2 = 0x20;
    } else {
        if (work->unk1 < 4) {
            work->unk1++;
        }
        work->unk2 = (work->unk2 + 1) % 64;
    }
    bright = work->unk1 * 127 / 4 + 0x80;

    for (i = 0; i < work->zeneiNum; i++) {
        if (Naibu_MsJyotaiChk(i, 6) == 1) {
            color = bright * 4 / 10;
        } else {
            color = work->unk5 != i ? bright : 0x80;
        }
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0, msParam, 0);
        param.unk0 = work->zeneiPrim[i];
        param.unk4 = 0x2D;
        param.unk8 = 0x76;
        param.unkC = i * 0x48 + 0x2F;
        param.unk10 = 0x185;
        param.unk14 = 0x4E;
        param.unk18 = color;
        param.unk1C = 0xFF;
        param.unk20 = 0x8A;
        param.unk24 = D_006A7108;
        param.unk28 = (s32)D_006A73A8;
        param.unk2C = (s32)D_006A7178;
        param.unk30 = (s32)D_006A7408;
        param.unk34 = (s32)D_006A6F68;
        param.unk38 = D_006A7428;
        WIN_Draw(&param);
        FSF_SetDispArea(0x76, i * 0x48 + 0x2F, 0x185, 0x4E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFontColor(color, color, color, 0xFF);
        FSF_SetFont(0);
        oldCamera = FSF_ChangeCamera(work->unk20);
        FSF_FlagOn(0x400);
        FSF_MoveFocus(1, 90.0f, 40.0f);
        FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_FlagOff(0x400);
        FSF_SetDispArea(0x76, i * 0x48 + 0x2F, 0x185, 0x4E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFont(1);
        FSF_SetFontColor(color, color, color, 0xFF);
        FSF_MoveFocus(1, 90.0f, 12.0f);
        FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_MoveFocus(1, 297.0f, 12.0f);
        FSF_Print("EN");
        FSF_FlagOn(0x8000);
        FSF_MoveFocus(1, 339.0f, 12.0f);
        FSF_SetRegion(0x153, 0x1E, 1);
        FSF_Print("%d", msParam[2]);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0xD, msParam[0], 4);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->zeneiPrim[i] + 0x12, msParam[1], 4);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x17, (s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk2, 3);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->zeneiPrim[i] + 0x1B, (s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk14[0], 3);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x27, GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE, 2);
        if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE != 50) {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x1F, glb_nextLvlExp[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE + 1] - GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk10, 6);
        } else {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x1F, 0, 6);
        }
        func_0068BED8(i, work->zeneiPrim[i]);
        WIN_CursorAnim(work->zeneiPrim[i] + 0xA, D_006A73E4, work->unk2, bright);
        FSF_ChangeCamera(oldCamera);
        if (work->selChara != i) {
            prim = work->zeneiPrim[i];
            p = B3D_Get2DDrawPrim(prim + 0x2C);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0x2B);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0xA);
            p->unk8 &= ~1;
        }
    }

    for (i = 0; i < work->koeiNum; i++) {
        if (Naibu_MsJyotaiChk(i + 3, 6) == 1) {
            color = bright * 4 / 10;
        } else {
            color = work->unk5 != i + 3 ? bright : 0x80;
        }
        param.unk0 = work->koeiPrim[i];
        param.unk4 = 0x2E;
        param.unk8 = 0x76;
        param.unkC = i * 0x38 + 0x107;
        param.unk10 = 0x185;
        param.unk14 = 0x3E;
        param.unk18 = color;
        param.unk1C = 0xFF;
        param.unk20 = 0x8A;
        param.unk24 = D_006A7458;
        param.unk28 = (s32)D_006A76F8;
        param.unk2C = (s32)D_006A74C8;
        param.unk30 = (s32)D_006A7770;
        param.unk34 = (s32)D_006A6F68;
        param.unk38 = D_006A7790;
        WIN_Draw(&param);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0, msParam, 0);
        FSF_SetDispArea(0x76, i * 0x38 + 0x107, 0x185, 0x3E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFont(0);
        FSF_SetFontColor(color, color, color, 0xFF);
        oldCamera = FSF_ChangeCamera(work->unk20);
        FSF_FlagOn(0x400);
        FSF_MoveFocus(1, 90.0f, 33.0f);
        FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0]);
        FSF_FlagOff(0x400);
        FSF_SetDispArea(0x76, i * 0x38 + 0x107, 0x185, 0x3E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFont(1);
        FSF_SetFontColor(color, color, color, 0xFF);
        FSF_MoveFocus(1, 90.0f, 12.0f);
        FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0]);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0xE, msParam[0], 4);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->koeiPrim[i] + 0x13, msParam[1], 4);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x18, (s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk2, 3);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->koeiPrim[i] + 0x1C, (s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unk14[0], 3);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x28, GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unkE, 2);
        if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unkE != 50) {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x20, glb_nextLvlExp[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unkE + 1] - GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unk10, 6);
        } else {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x20, 0, 6);
        }
        func_0068BED8(i + 3, work->koeiPrim[i]);
        WIN_CursorAnim(work->koeiPrim[i] + 0xB, D_006A7752, work->unk2, bright);
        FSF_ChangeCamera(oldCamera);
        if (work->selChara - 3 != i) {
            prim = work->koeiPrim[i];
            p = B3D_Get2DDrawPrim(prim + 0x2D);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0x2C);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0xB);
            p->unk8 &= ~1;
        }
    }
}
