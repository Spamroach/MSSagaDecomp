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
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
typedef struct SbmEquipResult { u8 unk0; u8 slot; u8 pad2[6]; s32 val[4]; u8 pad18[8]; } SbmEquipResult;
extern s16 D_006A6600[];
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern void SUBGAMEN_CharaPanelGetInfo(s32 *info);
extern void SUBGAMEN_CharaPanelSuspendOFF(void);
extern void SUBGAMEN_CharaPanelSelectChara(s32 chara);
extern void SUBGAMEN_SobiSetUpWinOpen(u8 memberNo);
extern void SUBGAMEN_SobiSetUpWinClose(void);
extern void SUBGAMEN_SobiSetUpWinGetInfo(s32 *info);
extern void SUBGAMEN_SobiSetUpWinChangeChara(u8 memberNo);
extern void SUBGAMEN_SobiSetUpWinSuspendOFF(void);
extern void SUBGAMEN_SobiSetUpWinBrightON(void);
extern void SUBGAMEN_SobiSetUpWinSetPieceCancel(void);
extern void SUBGAMEN_SobiSetUpWinDelSobiPiece(s32 slot);
extern void SUBGAMEN_SobiSetUpWinUpdateGetSobiIdx(void);
extern void SUBGAMEN_MSInfoWinOpen(u8 charaNo, s32 x, s32 y, s32 mode);
extern void SUBGAMEN_MSInfoWinClose(void);
extern void SUBGAMEN_MSInfoWinChangeChara(u8 charaNo);
extern void SUBGAMEN_MSInfoWinSuspendOFF(void);
extern void SUBGAMEN_SobiInfoWinOpen(u8 charaNo);
extern void SUBGAMEN_SobiInfoWinClose(void);
extern void SUBGAMEN_SobiInfoWinChangeChara(u8 charaNo);
extern void SUBGAMEN_SobiInfoWinSetCursor(u8 slot);
extern void SUBGAMEN_SobiInfoWinSuspendOFF(void);
extern void SUBGAMEN_TokushuInfoWinOpen(u8 memberNo);
extern void SUBGAMEN_TokushuInfoWinClose(void);
extern void SUBGAMEN_TokushuInfoWinChangeChara(u8 memberNo);
extern void SUBGAMEN_TokushuInfoWinChangeItem(s32 slot);
extern void SUBGAMEN_TokushuInfoWinSuspendOFF(void);
extern void SUBGAMEN_SelectBusoWinOpen(void);
extern void SUBGAMEN_SelectBusoWinClose(void);
extern void SUBGAMEN_SelectBusoWinGetInfo(s32 *info);
extern void SUBGAMEN_SelectBusoWinSuspendON(void);
extern void SUBGAMEN_SelectBusoWinSuspendOFF(void);
extern void SUBGAMEN_SelectBusoWinDispOFF(void);
extern void SUBGAMEN_SelectBusoWinDispOn(void);
extern void SUBGAMEN_SelectArmWinOpen(void);
extern void SUBGAMEN_SelectArmWinClose(void);
extern void SUBGAMEN_SelectArmWinGetInfo(s32 *info);
extern void SUBGAMEN_WarningWinOpen(s32 code, u16 *parts);
extern void SUBGAMEN_WarningWinClose(void);
extern void SUBGAMEN_WarningWinGetInfo(s32 *info);
extern void SUBGAMEN_DelSobiSelectWinOpen(s32 code, u8 memberNo, s32 slot0, s32 slot1);
extern void SUBGAMEN_DelSobiSelectWinClose(void);
extern void SUBGAMEN_DelSobiSelectWinGetInfo(s32 *info);
extern void AUTOSOBI_WinOpen(void);
extern void AUTOSOBI_WinClose(void);
extern void AUTOSOBI_WinGetInfo(KakuninWinInfo *out);
extern s32 SBMF_GlbAddEquipment(s32 charaNo, s32 itemNo, s32 oldType, s32 oldPart, s32 hand, u16 *outParts, SbmEquipResult *result, s32 *slots, s32 playSound);
extern s32 SBMF_GlbQueryEquipment(s32 charaNo, s32 itemNo, u16 *out, s32 *slots);
extern s32 func_0067F6C8(s32 itemNo);
extern void func_00680678(SubMainWork *work, s32 itemNo);
extern void func_00680D00(SubMainWork *work);
extern void func_00680D30(SubMainWork *work);
extern void func_00680D78(SubMainWork *work);
extern void func_00680DB0(s32 suspend);
extern void func_00681160(s32 memberNo, s32 part, s32 oldType, s32 oldPart, s32 slot);
extern s32 func_00682858(s32 itemNo);
extern void func_00682890(s32 charaNo, s32 kind);
/* code */
/* Equipment menu state machine of the sub screen: character select, slot select, part select, arm select, warning and removal confirmations, auto-equip. */
s32 func_0067FD00(SubMainWork *work)
{
    u16 parts[8];
    s32 slots[4];
    s32 result;
    s32 panelResult;
    s32 code;
    s32 msgNo;
    s32 i;
    u16 partType;
    GlbRec1DA8 *ms;

    switch (work->unk2) {
    case 0:
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[(s16)work->unk8], NULL);
        if (work->unk25 != 0) {
            work->unk18 = work->unk2C;
        }
        panelResult = work->unk28;
        if (panelResult == 1) {
            work->unkA = work->unk2C;
            func_00680D30(work);
            SUBGAMEN_SobiSetUpWinOpen(work->unkA);
            SUBGAMEN_MSInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0, 0x101, 0x38, 0);
            SUBGAMEN_SobiInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0);
            SUBGAMEN_TokushuInfoWinOpen(work->unkA);
            func_00680678(work, -1);
            work->unk2 = 1;
        } else if (panelResult == 2) {
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = 2;
            work->unk2 = 0;
        }
        break;
    case 1:
        func_00680678(work, -1);
        SUBGAMEN_SobiSetUpWinGetInfo(&work->unk28);
        SUBGAMEN_SobiInfoWinSetCursor(0xFF);
        SUBGAMEN_TokushuInfoWinChangeItem(-1);
        result = work->unk28;
        if (result == -1) {
            if (work->unk2C == -4) {
                msgNo = 5;
            } else if (work->unk2C == -3) {
                msgNo = 3;
            } else if (work->unk2C == -2) {
                msgNo = 6;
            } else if (work->unk2C == -1) {
                msgNo = -1;
            } else {
                if (work->unk30[0] == 0xFFFF) {
                    msgNo = 4;
                } else {
                    msgNo = func_0067F6C8(work->unk30[0]);
                }
                SUBGAMEN_SobiInfoWinSetCursor(work->unk2C);
                SUBGAMEN_TokushuInfoWinChangeItem(work->unk2C);
            }
            INFOW_ChangeMessage(msgNo, NULL);
        } else if (result == 3) {
            SUBGAMEN_SelectBusoWinOpen();
            work->unk2 = 2;
        } else if (result == 2) {
            SUBGAMEN_SobiSetUpWinClose();
            SUBGAMEN_MSInfoWinClose();
            SUBGAMEN_SobiInfoWinClose();
            SUBGAMEN_TokushuInfoWinClose();
            func_00680D00(work);
            func_00680D78(work);
            work->unk2 = 0;
        } else if (result == 10) {
            func_00680DB0(1);
            AUTOSOBI_WinOpen();
            work->unk2 = 10;
        } else if (result == 1) {
            func_00681160(work->unkA, work->unk30[0], work->unk30[1], work->unk30[2], work->unk2C);
            SUBGAMEN_SobiSetUpWinSuspendOFF();
        } else if (result == 4) {
            func_00681160(work->unkA, -1, -1, -1, work->unk2C);
            SUBGAMEN_SobiSetUpWinSuspendOFF();
            func_00680678(work, -1);
            work->unk26 = 1;
        } else if (result == 5 || result == 6) {
            if (result == 5) {
                work->unkA--;
                work->unkA = work->unk4 + work->unkA;
            } else {
                work->unkA++;
            }
            work->unkA %= work->unk4;
            SUBGAMEN_SobiSetUpWinChangeChara(work->unkA);
            SUBGAMEN_MSInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0);
            SUBGAMEN_SobiInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0);
            SUBGAMEN_TokushuInfoWinChangeChara(work->unkA);
            func_00680678(work, -1);
        }
        break;
    case 2:
        SUBGAMEN_SelectBusoWinGetInfo(&work->unk28);
        func_00680678(work, work->unk2C);
        INFOW_ChangeMessage(func_0067F6C8(work->unk2C), NULL);
        if (work->unk28 == 1) {
            work->unkC = work->unk2C;
            code = SBMF_GlbQueryEquipment(work->unkA, work->unkC, parts, slots);
            if (code == -1) {
                SUBGAMEN_SelectBusoWinClose();
                SUBGAMEN_SobiSetUpWinSuspendOFF();
                work->unk12 = -1;
                work->unk2 = 3;
            } else {
                func_00680DB0(1);
                SUBGAMEN_SelectBusoWinSuspendON();
                if (code < 7) {
                    SUBGAMEN_DelSobiSelectWinOpen(code, work->unkA, slots[0], slots[1]);
                    SUBGAMEN_SelectBusoWinSuspendOFF();
                    SUBGAMEN_SelectBusoWinDispOFF();
                    work->unk2 = 8;
                } else {
                    SUBGAMEN_WarningWinOpen(code, parts);
                    SUBGAMEN_SelectBusoWinSuspendOFF();
                    SUBGAMEN_SelectBusoWinDispOFF();
                    work->unk2 = 5;
                }
            }
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectBusoWinClose();
            SUBGAMEN_SobiSetUpWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    case 3:
        func_00680678(work, work->unkC);
        SUBGAMEN_SobiSetUpWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(4, NULL);
        result = work->unk28;
        if (result == 1) {
            if (func_00682858(work->unk30[0]) == 1 && work->unk12 < 0) {
                i = 0;
                while (1) {
                    work->unk48[i] = work->unk30[i];
                    i++;
                    if (i >= 3) {
                        break;
                    }
                }
                func_00680DB0(1);
                goto open_arm_win;
            }
            code = SBMF_GlbAddEquipment(work->unkA, work->unk30[0], work->unk30[1], work->unk30[2], work->unk12, parts, NULL, NULL, 1);
            if (code != -1) {
                func_00680DB0(1);
                SUBGAMEN_WarningWinOpen(code, parts);
                work->unk2 = 7;
            } else {
                SUBGAMEN_SobiSetUpWinSuspendOFF();
                work->unk26 = 1;
                work->unk2 = 1;
            }
        } else if (result == 2) {
            SUBGAMEN_SelectBusoWinOpen();
            work->unk2 = 2;
        } else if (result == 4) {
            SUBGAMEN_SobiSetUpWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    case 4:
        SUBGAMEN_SelectArmWinGetInfo(&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            SUBGAMEN_SelectArmWinClose();
            if (work->unk28 == 1) {
                work->unk54 = work->unk2C;
                code = SBMF_GlbAddEquipment(work->unkA, work->unk48[0], work->unk48[1], work->unk48[2], work->unk54, parts, NULL, slots, 1);
                if (code != -1) {
                    if (code < 7) {
                        SUBGAMEN_DelSobiSelectWinOpen(code, work->unkA, slots[0], slots[1]);
                        work->unk2 = 9;
                    } else {
                        SUBGAMEN_WarningWinOpen(code, parts);
                        work->unk2 = 6;
                    }
                } else {
                    func_00680DB0(0);
                    work->unk26 = 1;
                    work->unk2 = 1;
                }
            } else {
                SUBGAMEN_SobiSetUpWinSetPieceCancel();
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                SUBGAMEN_SelectBusoWinOpen();
                work->unk2 = 2;
            }
        }
        break;
    case 5:
    case 6:
    case 7:
        SUBGAMEN_WarningWinGetInfo(&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            SUBGAMEN_WarningWinClose();
            if (work->unk2 == 5 || work->unk2 == 7) {
            back_to_buso_win:
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                if (work->unk2 == 7) {
                    SUBGAMEN_SobiSetUpWinSetPieceCancel();
                    SUBGAMEN_SelectBusoWinOpen();
                } else {
                    SUBGAMEN_SelectBusoWinSuspendOFF();
                    SUBGAMEN_SelectBusoWinDispOn();
                }
                work->unk2 = 2;
            } else {
            open_arm_win:
                SUBGAMEN_SelectArmWinOpen();
                work->unk2 = 4;
            }
        }
        break;
    case 8:
    case 9:
        SUBGAMEN_DelSobiSelectWinGetInfo(&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            SUBGAMEN_DelSobiSelectWinClose();
            if (work->unk28 == 1) {
                if (work->unk2 == 8) {
                    work->unk12 = -1;
                    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0];
                    partType = ms->unk22[work->unk2C].type;
                    if (partType == 3) {
                        work->unk12 = 0;
                    } else if (partType == 4) {
                        work->unk12 = 1;
                    }
                    SUBGAMEN_SobiSetUpWinDelSobiPiece(work->unk2C);
                    func_00681160(work->unkA, -1, -1, -1, work->unk2C);
                    SUBGAMEN_SelectBusoWinClose();
                    work->unk2 = 3;
                } else {
                    SUBGAMEN_SobiSetUpWinDelSobiPiece(work->unk2C);
                    func_00681160(work->unkA, -1, -1, -1, work->unk2C);
                    SUBGAMEN_SobiSetUpWinUpdateGetSobiIdx();
                    SBMF_GlbAddEquipment(work->unkA, work->unk48[0], work->unk48[1], work->unk48[2], work->unk54, NULL, NULL, NULL, 1);
                    work->unk2 = 1;
                }
                func_00680678(work, work->unkC);
                SUBGAMEN_SobiSetUpWinSuspendOFF();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                work->unk26 = 1;
            } else {
                if (work->unk2 == 8) {
                    goto back_to_buso_win;
                }
                goto open_arm_win;
            }
        }
        break;
    case 10:
        AUTOSOBI_WinGetInfo((KakuninWinInfo *)&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            AUTOSOBI_WinClose();
            func_00680DB0(0);
            if (work->unk28 == 1) {
                func_00682890(work->unkA, work->unk2C);
                func_00680678(work, -1);
                work->unk26 = 1;
            }
            work->unk2 = 1;
        }
        break;
    }
    return 1;
}
