#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoMainWork { u8 state; u8 unk1; u8 unk2; u8 result; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s8 unk8; s8 unk9; u8 padA[2]; u16 unkC[3]; u16 unk12[3]; s32 unk18; s32 unk1C; s32 unk20; s16 unk24[5]; s16 unk2E[5]; s16 turn; s8 unk3A[4]; s8 unk3E; s8 unk3F; u8 unk40; u8 pad41[0x1F]; } SentoMainWork;
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
typedef struct SentoNaibuCmd { u8 kind; u8 pad1; u16 waza; u16 unk4; u8 target[0xC]; } SentoNaibuCmd;
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[0x59]; SentoActHit hit[11]; u8 padED[0xB5B]; } SentoActResult;
extern Task *D_005DD800;
extern SentoComd comd[];
extern s8 teki[5];
extern u8 sentoItemCnt[][0x3D7];
extern u8 sentoScriptBuf[];
extern SentoActResult actionResult[];
extern s8 winPoseFlag;
extern s8 sentoKekka;
extern void func_0051D7E0(Task *task);
extern s32 SEM_CheckEndLoadSentoData(void);
extern s32 func_0051CC28(void);
extern void SNTZENEIW_Open(void);
extern void SNTKOEIW_Open(void);
extern void SEM_StartSentoEnshutsu(void);
extern void SNTSTW_Open(void);
extern void SEM_PlaySentoEnshutsu(s32 kind);
extern void INFOW_Close(void);
extern s32 SEM_GetSentoEnshutsuPlayStat(void);
extern s32 EVMF_IsUseMsg(void);
extern void EVMF_SetPriority(s32 priority);
extern s32 func_0051D610(SentoMainWork *work, s8 kind);
extern void MakeTekiHenkanIdxTbl(void);
extern s32 SentoNaibu_KodoKanoChk(u8 id);
extern void BLGF_BattleLogic(SentoComd *cmd, s8 *tekiKodo);
extern void BLGF_BattleLogic2(SentoComd *cmd);
extern void SNTTEKIW_Open(void);
extern void SNTTEKIW_Close(void);
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
extern void SentoNaibu_SetCommand(u8 id, SentoNaibuCmd *cmd);
extern void SNTCMD_Open(s32 id);
extern void SNTCMD_Close(s32 id);
extern void SNTCMD_GetInfo(s32 id, s32 *info);
extern void SNTCMD_SuspendON(s32 id);
extern void SNTCMD_SuspendOFF(s32 id);
extern void SNTCMD_DispON(s32 id);
extern void SNTCMD_DispOFF(s32 id);
extern s32 SNTCMD_IsEnd(s32 id);
extern void SNTZENEIW_SetActive(s32 id);
extern void SELLIST_BukiOpen(u8 id, u8 mode, u16 charge);
extern void SELLIST_BukiGetInfo(s32 *info);
extern void SELLIST_BukiDispON(void);
extern void SELLIST_BukiDispOFF(void);
extern void SELLIST_BukiClose(void);
extern void SELLIST_ChargeOpen(u8 id);
extern void SELLIST_ChargeGetInfo(s32 *info);
extern void SELLIST_ChargeDispON(void);
extern void SELLIST_ChargeDispOFF(void);
extern void SELLIST_ChargeClose(void);
extern void SELLIST_TechnicOpen(u8 id);
extern void SELLIST_TechnicGetInfo(s32 *info);
extern void SELLIST_TechnicDispON(void);
extern void SELLIST_TechnicDispOFF(void);
extern void SELLIST_TechnicClose(void);
extern void SELLIST_ItemOpen(u8 id, u8 *itemCnt);
extern void SELLIST_ItemGetInfo(s32 *info);
extern void SELLIST_ItemDispON(void);
extern void SELLIST_ItemDispOFF(void);
extern void SELLIST_ItemClose(void);
extern void func_0051CEA0(SentoMainWork *work, s8 num);
extern void SNTKOEISELW_Open(void);
extern void SNTKOEISELW_GetInfo(s32 *info);
extern void SNTKOEISELW_Close(void);
extern void SNTALLW_Open(void);
extern void SNTTGTSEL_Start(u8 id, s32 kind, s32 no);
extern void SNTTGTSEL_GetData(s32 *result, u8 *target);
extern void SNTTGTSEL_End(void);
extern s32 Sento_GetShagekiChk(u16 no);
extern void SNTZENEIW_Kotai(s32 id, s32 koeiNo);
extern void SEM_StartCharaChange(u8 id, u8 koeiNo);
extern void SentoNaibu_KotaiJikko(u8 id, u8 koeiNo);
extern void SNTSTW_UpdateStatus(s32 id);
extern s32 SNTZENEIW_IsEndKotai(void);
extern s32 SEM_CheckEndCharaChange(void);
extern void SK_ConfusionCheck(SentoComd *cmd);
extern void SK_SentoKeisanMain(SentoComd *cmd);
extern void SEM_LoadTurnKodo1Data(void);
extern void SEM_StopSentoEnshutsu(void);
extern void SEM_RestartPlaySentoEnshutsu(void);
extern void func_0051CFE0(s16 *defeated, u16 *drops);
extern void func_0051D3D8(u16 *drops, u16 *counts);
extern void SentoNaibu_JyotaiJikko(void);
extern s32 SentoNaibu_ChargeZogen(u8 id, s32 delta);
extern void SNTZENEIW_ChangeCharge(s32 id, s16 charge);
extern void SNTZENEIW_ChangeHP(s32 id, s16 hp);
extern void SNTZENEIW_ChangeTP(s32 id, s16 tp);
extern void SNTZENEIW_UpdateStatus(s32 id);
extern void SNTKOEIW_ChangeCharge(s32 id, s16 charge);
extern s32 Sento_GetTokushu(u8 id, s8 no);
extern void SES_SetTurnRecoverHP(s32 id, s32 hp);
extern void SNTANALYSEW_SetEnemyInfo(void);
extern void GAMEOVER_Start(void);
extern void EDEF_EndEffectBreak(void);
extern s32 EDEF_EndEffectQuery(void);
extern void SNTZENEIW_Close(void);
extern void SNTKOEIW_Close(void);
extern void SNTSTW_Close(void);
extern void SEM_EndSentoEnshutsu(void);
extern void SNTEND_Start(u16 *data);
extern void ComonNaibu_SetKakutokuExp(s32 exp);
extern s32 SEM_CheckEndSentoEnshutsu(void);
extern void EVMF_ExitMsg(void);
/* code */
/* Main battle task: loads the battle, runs the turn loop (command input, battle logic, effects) and the win/lose/escape endings. */
/* Matching notes: the locals are reused the way the original does (i/j/no for every loop, `value` and `slot`
 * for several temporaries, in case 0x16 j is the unit and i the charge amount / inner counter); `order` is
 * set in the for-init of the reserve loop in cases 6/8. Splitting them changes the register allocation. */
void func_0051D7E0(Task *task)
{
    SentoNaibuCmd cmd;
    u16 endData[8];
    s32 info[2];
    s16 itemNo[2];
    s32 flag;
    SentoMainWork *work;
    SentoActResult *act;
    s8 *order;
    SentoMainWork *work2;
    s8 id;
    s8 stat;
    s32 done;
    s32 no;
    s32 i;
    s32 j;
    s32 tokushu;
    s32 value;
    u16 item;
    s32 tekiNo;
    s32 *tekiFlags;
    s32 slot;

    work = (SentoMainWork *)D_005DD800->state;
    work2 = work; /* the original reads the order list (case 5) and the dropped items (case 0x29) through a second pointer */
    switch (work->state) {
    case 0:
        if (SEM_CheckEndLoadSentoData() != 0) {
            work->unk9 = _DISC_RegistReadFile(0x4382, 4, (u32)sentoScriptBuf);
            if (work->unk9 >= 0) {
                if (GLB_DATA->unk12F53 == 0xFF) {
                    GLB_DATA->unk12F53 = func_0051CC28();
                }
                work->state = 1;
            }
        }
        break;
    case 1:
        SWEF_SwEffectTrigger();
        SNTZENEIW_Open();
        SNTKOEIW_Open();
        SEM_StartSentoEnshutsu();
        SNTSTW_Open();
        SEM_PlaySentoEnshutsu(1);
        if (GLB_DATA->unk12F53 == 0) {
            INFOW_Open(0x63, NULL);
            work->unk3E = 45;
        } else if (GLB_DATA->unk12F53 == 2) {
            INFOW_Open(0x64, NULL);
            work->unk3E = 45;
        } else {
            work->unk3E = -1;
        }
        work->state = 2;
        break;
    case 2:
        if (work->unk3E > 0) {
            work->unk3E--;
        } else {
            if (work->unk3E == 0) {
                INFOW_Close();
                work->unk3E = -1;
            }
            if (SEM_GetSentoEnshutsuPlayStat() == 0 && DISC_ReadEndChk(work->unk9) == 1 && EVMF_IsUseMsg() != 0) {
                ((s32 (*)(s32))EVMF_SetPriority)(0x80); /* returns a value in the original; the merged definition is void */
                work->unk3E = 0;
                work->state = 3;
            }
        }
        break;
    case 3:
        if (func_0051D610(work, 0) == 4) {
            if (GLB_DATA->unk12F53 == 0) {
                for (i = 6; i < 12; i++) {
                    comd[i].unk0 = 0xFF;
                    for (j = 0; j < 11; j++) {
                        comd[i].unk1[j] = 0xFF;
                    }
                    comd[i].unkD = 0xFF;
                    comd[i].unkE = 0xFFFF;
                    comd[i].unk10 = 0xFFFF;
                    teki[i - 6] = -1;
                }
                work->unk6 = 0;
                work->state = 6;
            } else if (GLB_DATA->unk12F53 == 1) {
                work->state = 8;
            } else {
                for (i = 0; i < 6; i++) {
                    comd[i].unk0 = 0xFF;
                    for (j = 0; j < 12; j++) {
                        comd[i].unk1[j] = 0xFF;
                    }
                    comd[i].unkD = 0xFF;
                    comd[i].unkE = 0xFFFF;
                    comd[i].unk10 = 0xFFFF;
                }
                work->state = 7;
            }
        }
        break;
    case 6:
        MakeTekiHenkanIdxTbl();
        work->unk1 = 0;
        if (Naibu_MsJyotaiChk(0, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(1, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(2, 6) == 0) {
            work->unk1++;
        }
        for (i = 3, order = work->unk3A; i < 6; i++) {
            comd[i].unk0 = 0xFF;
            for (j = 0; j < 11; j++) {
                comd[i].unk1[j] = 0xFF;
            }
            comd[i].unkD = 0xFF;
            comd[i].unkE = 0xFFFF;
            comd[i].unk10 = 0xFFFF;
        }
        flag = 0;
        work->unk8 = 0;
        for (no = 0; no < 3; no++) {
            if (SentoNaibu_KodoKanoChk(no) < 0) {
                if (Naibu_MsJyotaiChk(no, 6) != 0) {
                    comd[no].unk0 = 0xFF;
                } else {
                    comd[no].unk0 = no;
                }
                comd[no].unk1[0] = 0xFF;
                comd[no].unkD = 0;
                comd[no].unkE = 0xFFFF;
            } else {
                order[work->unk8] = no;
                work->unk8++;
                flag = 1;
            }
        }
        order[work->unk8] = -1;
        if (flag == 1) {
            SEM_PlaySentoEnshutsu(2);
            if (work->unk3E == 0) {
                INFOW_Open(-1, NULL);
            }
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 0x3D7; j++) {
                    sentoItemCnt[i][j] = GLB_DATA->unk7B2[j];
                }
            }
            work->unk6 = 0;
            work->state = 9;
            work->unk8 = 0;
        } else {
            work->state = 0xC;
            SEM_PlaySentoEnshutsu(2);
        }
        break;
    case 9:
        if (func_0051D610(work, 6) == 4) {
            SNTTEKIW_Open();
            work->state = 5;
        }
        break;
    case 7:
        MakeTekiHenkanIdxTbl();
        BLGF_BattleLogic(&comd[6], teki);
        SEM_PlaySentoEnshutsu(2);
        work->state = 0xA;
        break;
    case 0xA:
        if (func_0051D610(work, 6) == 4) {
            work->state = 0xC;
            return;
        }
        break;
    case 8:
        MakeTekiHenkanIdxTbl();
        BLGF_BattleLogic(&comd[6], teki);
        work->unk1 = 0;
        if (Naibu_MsJyotaiChk(0, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(1, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(2, 6) == 0) {
            work->unk1++;
        }
        for (i = 3, order = work->unk3A; i < 6; i++) {
            comd[i].unk0 = 0xFF;
            for (j = 0; j < 11; j++) {
                comd[i].unk1[j] = 0xFF;
            }
            comd[i].unkD = 0xFF;
            comd[i].unkE = 0xFFFF;
            comd[i].unk10 = 0xFFFF;
        }
        flag = 0;
        work->unk8 = 0;
        for (no = 0; no < 3; no++) {
            if (SentoNaibu_KodoKanoChk(no) < 0) {
                if (Naibu_MsJyotaiChk(no, 6) != 0) {
                    comd[no].unk0 = 0xFF;
                } else {
                    comd[no].unk0 = no;
                }
                comd[no].unk1[0] = 0xFF;
                comd[no].unkD = 0;
                comd[no].unkE = 0xFFFF;
            } else {
                order[work->unk8] = no;
                work->unk8++;
                flag = 1;
            }
        }
        order[work->unk8] = -1;
        work->state = 0xB;
        if (flag == 1) {
            SEM_PlaySentoEnshutsu(2);
            SNTSTW_Open();
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 0x3D7; j++) {
                    sentoItemCnt[i][j] = GLB_DATA->unk7B2[j];
                }
            }
            work->unk8 = 0;
            work->unk3F = 5;
            work->unk6 = 0;
        } else {
            work->unk3F = 0xC;
            SEM_PlaySentoEnshutsu(2);
        }
        break;
    case 0xB:
        if (func_0051D610(work, 6) == 4) {
            if (work->unk3F == 5) {
                SNTTEKIW_Open();
            }
            work->state = work->unk3F;
        }
        break;
    case 5:
        id = work->unk3A[work->unk8];
        order = work2->unk3A;
        done = 0;
        switch (work->unk6) {
        case 0:
            if (func_0051D610(work, 3) == 4) {
                if (Naibu_CharJyotaiChk(id, 3) == 1) {
                    SentoNaibu_SetCommand(id, &cmd);
                    comd[id].unk0 = id;
                    for (i = 0; i < 12; i++) {
                        comd[id].unk1[i] = cmd.target[i];
                    }
                    comd[id].unkD = cmd.kind;
                    comd[id].unkE = cmd.waza;
                    comd[id].unk10 = cmd.unk4;
                    if (order[work->unk8 + 1] == -1) {
                        SNTTEKIW_Close();
                        if (work->unk8 > 0) {
                            INFOW_Close();
                        }
                        work->state = 0xC;
                        done = 1;
                        work->unk6 = 0x11;
                    } else {
                        work->unk8++;
                    }
                } else {
                    if (work->unk3E == 0) {
                        INFOW_Open(-1, NULL);
                    }
                    SNTCMD_Open(id);
                    SNTZENEIW_SetActive(id);
                    work->unk6 = 1;
                }
            }
            break;
        case 1:
            SNTCMD_GetInfo(id, info);
            if (info[0] == -1) {
                INFOW_ChangeMessage(info[1] + 0x1B, NULL);
                break;
            }
            if (info[0] == 2) {
                work->unk7 = 8;
            } else if (info[0] == 3) {
                work->unk7 = 9;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
                break;
            } else {
                work->unk7 = info[1];
            }
            switch (work->unk7) {
            case 0:
                comd[id].unkD = 1;
                comd[id].unk0 = id;
                SELLIST_BukiOpen(id, 0, 0xFFFF);
                SNTCMD_SuspendON(id);
                work->unk6 = 2;
                break;
            case 1:
                comd[id].unk0 = id;
                comd[id].unkD = 3;
                SELLIST_ChargeOpen(id);
                SNTCMD_SuspendON(id);
                work->unk6 = 3;
                break;
            case 2:
                comd[id].unkD = 2;
                comd[id].unk0 = id;
                SELLIST_TechnicOpen(id);
                SNTCMD_SuspendON(id);
                work->unk6 = 4;
                break;
            case 3:
                no = id;
                comd[no].unkD = 4;
                comd[no].unk0 = no;
                func_0051CEA0(work, no);
                SELLIST_ItemOpen(no, sentoItemCnt[no]);
                SNTCMD_SuspendON(no);
                work->unk6 = 5;
                break;
            case 4:
                comd[id].unk1[1] = 0xFF;
                comd[id].unk0 = id;
                comd[id].unk1[0] = id;
                comd[id].unkD = 5;
                comd[id].unkE = 0xFFFF;
                comd[id].unk10 = 0xFFFF;
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->unk8 = id;
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
                break;
            case 5:
                comd[id].unk1[1] = 0xFF;
                comd[id].unk0 = id;
                comd[id].unk1[0] = id;
                comd[id].unkD = 6;
                comd[id].unkE = 0xFFFF;
                comd[id].unk10 = 0xFFFF;
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->unk8 = id;
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
                break;
            case 6:
                SNTKOEISELW_Open();
                SNTCMD_DispOFF(id);
                work->unk6 = 8;
                break;
            case 7:
                comd[id].unk1[1] = 0xFF;
                comd[id].unk0 = id;
                comd[id].unk1[0] = id;
                comd[id].unkD = 8;
                comd[id].unkE = 0xFFFF;
                comd[id].unk10 = 0xFFFF;
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->unk8 = id;
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
                break;
            case 8:
                flag = 0;
                for (no = work->unk8 - 1; no >= 0; no--) {
                    if (order[no] >= 0) {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 1) {
                    work->unk8 = no;
                    if (comd[order[work->unk8]].unkD == 4) {
                        itemNo[0] = comd[order[work->unk8]].unkE;
                        sentoItemCnt[id][itemNo[0]] = sentoItemCnt[order[work->unk8]][itemNo[0]];
                    }
                    SNTCMD_Close(id);
                    work->unk6 = 0;
                } else {
                    SNTCMD_SuspendOFF(id);
                    work->unk6 = 1;
                }
                break;
            case 9:
                SNTALLW_Open();
                SNTCMD_DispOFF(id);
                SNTTEKIW_Close();
                work->unk6 = 10;
                break;
            }
            break;
        case 2:
            SELLIST_BukiGetInfo(info);
            if (info[1] != 0xFFFF && work->unk3E == 0) {
                slot = GLB_DATA->unk22FC[info[1] & 0x7FFF].unk20;
                INFOW_ChangeMessage(slot + 0xCD, NULL);
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                comd[id].unk10 = 0xFF;
                SELLIST_BukiDispOFF();
                SNTTGTSEL_Start(id, 0, info[1] & 0x7FFF);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xB;
            } else if (info[0] == 2) {
                SELLIST_BukiClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 3:
            SELLIST_ChargeGetInfo(info);
            if (info[1] != 0xFFFF && work->unk3E == 0) {
                INFOW_ChangeMessage(info[1] + 0x324, NULL);
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                SELLIST_ChargeDispOFF();
                if (Sento_GetShagekiChk(info[1]) != 0) {
                    SELLIST_BukiOpen(id, 1, info[1]);
                    work->unk6 = 0xC;
                } else {
                    comd[id].unk10 = 0xFFFF;
                    SNTTGTSEL_Start(id, 3, info[1]);
                    SNTTEKIW_Close();
                    SNTCMD_DispOFF(id);
                    work->unk6 = 0xD;
                }
            } else if (info[0] == 2) {
                SELLIST_ChargeClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 4:
            SELLIST_TechnicGetInfo(info);
            if (work->unk3E == 0) {
                if (info[1] != 0xFFFF) {
                    INFOW_ChangeMessage(info[1] + 0x2E5, NULL);
                } else {
                    INFOW_ChangeMessage(-1, NULL);
                }
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                comd[id].unk10 = 0xFF;
                SELLIST_TechnicDispOFF();
                SNTTGTSEL_Start(id, 2, info[1]);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xE;
            } else if (info[0] == 2) {
                SELLIST_TechnicClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 5:
            SELLIST_ItemGetInfo(info);
            if (work->unk3E == 0) {
                if (info[1] != 0xFFFF) {
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_ChangeMessage(slot + 0x71, NULL);
                } else {
                    INFOW_ChangeMessage(-1, NULL);
                }
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                comd[id].unk10 = 0xFF;
                SELLIST_ItemDispOFF();
                SNTTGTSEL_Start(id, 1, info[1]);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xF;
            } else if (info[0] == 2) {
                SELLIST_ItemClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 8:
            SNTKOEISELW_GetInfo(info);
            INFOW_ChangeMessage(0x23, NULL);
            if (info[0] == 1) {
                if ((s8)GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk1 > 0) {
                    GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk1--;
                }
                SNTKOEISELW_Close();
                SNTTEKIW_Close();
                SNTCMD_Close(id);
                SNTZENEIW_SetActive(-1);
                SNTZENEIW_Kotai(id, info[1]);
                SEM_StartCharaChange(id, info[1]);
                SentoNaibu_KotaiJikko(id, info[1]);
                INFOW_ChangeMessage(0x5F, NULL);
                SNTSTW_UpdateStatus(id);
                work->unk6 = 0x10;
            } else if (info[0] == 2) {
                SNTKOEISELW_Close();
                SNTCMD_DispON(id);
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 10:
            flag = SNTALLW_IsEnd();
            if (flag == 1) {
                SNTCMD_DispON(id);
                SNTCMD_SuspendOFF(id);
                SNTTEKIW_Open();
                work->unk6 = 1;
            }
            break;
        case 11:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_BukiClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTGTSEL_End();
                SNTTEKIW_Open();
                SNTCMD_DispON(id);
                SELLIST_BukiDispON();
                work->unk6 = 2;
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0xCD, NULL);
                }
            }
            break;
        case 12:
            SELLIST_BukiGetInfo(info);
            if (info[0] == 1) {
                comd[id].unk10 = info[1];
                SELLIST_BukiDispOFF();
                SNTTGTSEL_Start(id, 3, comd[id].unkE);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xD;
            } else if (info[0] == 2) {
                SELLIST_BukiClose();
                SNTCMD_DispON(id);
                SELLIST_ChargeDispON();
                work->unk6 = 3;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 13:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                if (Sento_GetShagekiChk(comd[id].unkE) != 0) {
                    SELLIST_BukiClose();
                }
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_ChargeClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                if (Sento_GetShagekiChk(comd[id].unkE) != 0) {
                    SELLIST_BukiDispON();
                    SNTCMD_DispON(id);
                    work->unk6 = 0xC;
                } else {
                    SNTCMD_DispON(id);
                    SELLIST_ChargeDispON();
                    work->unk6 = 3;
                }
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0x324, NULL);
                }
            }
            break;
        case 14:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_TechnicClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SNTCMD_DispON(id);
                SELLIST_TechnicDispON();
                work->unk6 = 4;
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0x2E5, NULL);
                }
            }
            break;
        case 15:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_ItemClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SNTCMD_DispON(id);
                SELLIST_ItemDispON();
                work->unk6 = 5;
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0x71, NULL);
                }
            }
            break;
        case 16:
            if (SNTZENEIW_IsEndKotai() != 0 && SEM_CheckEndCharaChange() != 0) {
                SNTTEKIW_Open();
                work->unk6 = 0;
            }
            break;
        }
        if (done == 0) {
            break;
        }
    case 0xC:
        SK_ConfusionCheck(comd);
        if (GLB_DATA->unk12F53 == 1 || work->turn != 0) {
            BLGF_BattleLogic2(comd);
        }
        SK_SentoKeisanMain(comd);
        SEM_LoadTurnKodo1Data();
        work->state = 0xD;
        SEM_StopSentoEnshutsu();
    case 0xD:
        if (SNTCMD_IsEnd(work->unk3A[work->unk8]) != 0) {
            SNTZENEIW_SetActive(-1);
            work->state = 0xE;
        }
        break;
    case 0xE:
        if (SEM_GetSentoEnshutsuPlayStat() == 0 && func_0051D610(work, 4) == 4) {
            SEM_PlaySentoEnshutsu(3);
            work->state = 0x11;
        }
        break;
    case 0x11:
        stat = SEM_GetSentoEnshutsuPlayStat();
        if (stat == 0) {
            work->state = 0x12;
        } else if (stat == 4) {
            SEM_RestartPlaySentoEnshutsu();
        } else if (stat == 6) {
            work->state = 0x12;
        }
        break;
    case 0x12:
        work->unk1 = 0;
        if (Naibu_MsJyotaiChk(0, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(1, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(2, 6) == 0) {
            work->unk1++;
        }
        work->unk2 = 0;
        for (i = 0; i < 5; i++) {
            if (Naibu_MsJyotaiChk(i + 6, 6) == 0) {
                work->unk24[work->unk2] = -1;
                work->unk2++;
            } else {
                work->unk24[i] = GLB_DATA->unk12F60[i].unk0;
            }
        }
        flag = 0;
        for (i = 0; i < 8; i++) {
            act = &actionResult[i];
            if (act->kind == 8 || (act->kind == 2 && act->waza == 0x3A) || (act->kind == 4 && act->waza == 0x374)) {
                if (act->chara[0] >= 6) {
                    no = work->unk2;
                    flag = 1;
                } else {
                    no = work->unk1;
                    flag = 2;
                }
                for (j = 0; j < no; j++) {
                    if (act->hit[act->chara[j + 1]].result == 9 || act->hit[act->chara[j + 1]].result == 0x1F) {
                        break;
                    }
                }
                if (j == no) {
                    if (flag == 1) {
                        work->unk2 = 0;
                    } else {
                        flag = 3;
                    }
                    break;
                }
            }
        }
        if (work->unk1 == 0) {
            SNDDRV_StopSound(GLB_DATA->unk22878);
            SNDDRV_StopSound(GLB_DATA->unk2287C);
            GAMEOVER_Init();
            sentoKekka = 2;
            work->state = 0x14;
            work->unk20 = 0;
        } else if (flag == 3) {
            sentoKekka = 3;
            SEM_PlaySentoEnshutsu(4);
            work->unk20 = 0;
            work->state = 0x1A;
        } else if (work->unk2 == 0) {
            work->unk18 = 0;
            for (i = 0; i < 5; i++) {
                if (work->unk24[i] != -1) {
                    work->unk18 += GLB_DATA->unk12FB0[work->unk24[i]].unkC;
                }
            }
            work->unk1C = 0;
            for (i = 0; i < 5; i++) {
                if (work->unk24[i] != -1) {
                    work->unk1C += GLB_DATA->unk12FB0[work->unk24[i]].unkE;
                }
            }
            func_0051CFE0(work->unk24, work->unkC);
            func_0051D3D8(work->unkC, work->unk12);
            sentoKekka = 1;
            work->state = 0x27;
        } else {
            work->state = 0x15;
        }
        break;
    case 0x15:
        if (func_0051D610(work, 2) == 4) {
            work->state = 0x16;
            return;
        }
        break;
    case 0x16:
        SentoNaibu_JyotaiJikko();
        for (j = 0; j < 3; j++) {
            if (GLB_DATA->unk12F53 != 2 || work->turn != 0) {
                if (Naibu_MsJyotaiChk(j, 6) == 0) {
                    slot = GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk0;
                    i = (GLB_DATA->unk1DA8[slot].unk74 & 0x02000000) ? 3 : 2;
                    SNTZENEIW_ChangeCharge(j, SentoNaibu_ChargeZogen(j, i));
                    SNTZENEIW_ChangeHP(j, Naibu_GetNowHp(j));
                    SNTZENEIW_ChangeTP(j, Naibu_GetNowTp(j));
                    SNTSTW_UpdateStatus(j);
                    SNTZENEIW_UpdateStatus(j);
                }
            } else if (Naibu_MsJyotaiChk(j, 6) == 0) {
                value = GLB_DATA->unkB89[j];
                SNTZENEIW_ChangeCharge(j, (s8)GLB_DATA->unkB90[value].unk1);
                SNTZENEIW_ChangeHP(j, Naibu_GetNowHp(j));
                SNTZENEIW_ChangeTP(j, Naibu_GetNowTp(j));
                SNTSTW_UpdateStatus(j);
                SNTZENEIW_UpdateStatus(j);
            }
        }
        if (GLB_DATA->unk12F53 != 2 || work->turn != 0) {
            for (j = 3; j < 6; j++) {
                if (Naibu_MsJyotaiChk(j, 6) == 0) {
                    slot = GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk0;
                    i = (GLB_DATA->unk1DA8[slot].unk74 & 0x01000000) ? 2 : 1;
                    SNTKOEIW_ChangeCharge(j, SentoNaibu_ChargeZogen(j, i));
                    value = 0;
                    for (i = 0; i < 10; i++) {
                        tokushu = Sento_GetTokushu(j, i);
                        if (tokushu & 0x80000) {
                            value += 5;
                        }
                        if (tokushu & 0x100000) {
                            value += 10;
                        }
                        if (tokushu & 0x200000) {
                            value += 20;
                        }
                    }
                    Naibu_HpZogen(j, Naibu_GetMaxHp(j) * value / 100);
                    if (GLB_DATA->unk1DA8[slot].unk74 & 0x400000) {
                        Naibu_SetMsJyotaiKaijyo(j, 0x14);
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFFEFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFFBFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFEFFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFBFFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFEFFFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFBFFFF;
                    }
                    if (GLB_DATA->unk1DA8[slot].unk74 & 0x800000) {
                        Naibu_SetCharJyotaiKaijyo(j, 10);
                    }
                }
            }
        }
        if (GLB_DATA->unk12F53 != 0 || work->turn != 0) {
            for (j = 6; j < 11; j++) {
                if (Naibu_MsJyotaiChk(j, 6) == 0) {
                    tekiNo = GLB_DATA->unk12F60[j - 6].unk0;
                    tekiNo = GLB_DATA->unk12FB0[tekiNo].unk2;
                    tekiFlags = &GLB_DATA->unk1BAE8[tekiNo].unk60;
                    i = 2;
                    if (*tekiFlags & 0x80) {
                        i = 3;
                    }
                    if (*tekiFlags & 0x100) {
                        i += 2;
                    }
                    if (*tekiFlags & 0x200) {
                        i += 3;
                    }
                    SentoNaibu_ChargeZogen(j, i);
                    i = 0;
                    if (*tekiFlags & 0x400) {
                        i = 100;
                    }
                    if (*tekiFlags & 0x800) {
                        i = 300;
                    }
                    if (*tekiFlags & 0x1000) {
                        i = 500;
                    }
                    value = Naibu_GetNowHp(j);
                    SES_SetTurnRecoverHP(j, Naibu_HpZogen(j, i) - value);
                }
            }
        }
        if (work->turn < 0x7FFF) {
            work->turn++;
        } else {
            work->turn = 1;
        }
        SNTANALYSEW_SetEnemyInfo();
        work->state = 8;
        break;
    case 0x27:
        if (func_0051D610(work, 5) == 4) {
            if (winPoseFlag & 2) {
                work->unk20 = 80;
                work->unk40 = GLB_DATA->unk22878;
                work->state = 0x18;
                return;
            }
            work->unk20 = 0;
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk22878, 20);
            }
            if (EvtGetHairetsu(0x66, 1) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk2287C, 20);
            }
            work->state = 0x13;
        }
        break;
    case 0x13:
        if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
            if (GLB_DATA->unk22878 == 0x1D) {
                work->unk40 = 0x25;
            } else {
                work->unk40 = 0x26;
            }
            work->unk3E = 0;
            if (SNDDRV_RegistSndData_SYS((s8)work->unk40) == 0) {
                SNDDRVN_StreamPause((s8)work->unk40, 1);
                SNDDRV_StartSound((s8)work->unk40);
                work->state = 0x1B;
            }
        } else {
            work->state = 0x1B;
        }
        break;
    case 0x14:
        work->unk40 = 0x27;
        if (SNDDRV_RegistSndData_SYS(0x27) == 0) {
            SNDDRVN_StreamPause((s8)work->unk40, 1);
            SNDDRV_StartSound((s8)work->unk40);
            work->state = 0x1C;
        }
        break;
    case 0x1B:
        if (++work->unk3E >= 50 || SND_AllStopChk() != 0) {
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRVN_StreamPause((s8)work->unk40, 0);
            }
            work->unk20 = 0;
            SEM_PlaySentoEnshutsu(4);
            work->state = 0x18;
        }
        break;
    case 0x1C:
        if (SND_AllStopChk() != 0) {
            SNDDRVN_StreamPause((s8)work->unk40, 0);
            SND_SetEffect(8);
            GAMEOVER_Start();
            SEM_PlaySentoEnshutsu(4);
            work->unk20 = 0;
            work->state = 0x19;
        }
        break;
    case 0x18:
        if (++work->unk20 >= 80) {
            EDEF_EndEffectBoot();
            work->state = 0x21;
        }
        break;
    case 0x19:
        if (GAMEOVER_IsEnd() != 0) {
            work->state = 0x22;
        }
        break;
    case 0x1A:
        if (++work->unk20 >= 40) {
            EDEF_EndEffectBoot();
            work->state = 0x23;
        }
        break;
    case 0x21:
        if (EDEF_EndEffectQuery() == 0) {
            if (SEM_GetSentoEnshutsuPlayStat() != 0) {
                SEM_StopSentoEnshutsu();
            }
            work->state = 0x1E;
        }
        break;
    case 0x22:
        if (EDEF_EndEffectQuery() == 0) {
            if (SEM_GetSentoEnshutsuPlayStat() != 0) {
                SEM_StopSentoEnshutsu();
            }
            work->state = 0x1F;
        }
        break;
    case 0x23:
        if (EDEF_EndEffectQuery() == 0) {
            if (SEM_GetSentoEnshutsuPlayStat() != 0) {
                SEM_StopSentoEnshutsu();
            }
            work->state = 0x20;
        }
        break;
    case 0x1E:
        if (SEM_GetSentoEnshutsuPlayStat() == 0) {
            SNTZENEIW_Close();
            SNTKOEIW_Close();
            SNTSTW_Close();
            SEM_EndSentoEnshutsu();
            SNTEND_Init();
            endData[7] = work->unk18;
            endData[6] = work->unk1C;
            endData[0] = work->unkC[0];
            endData[1] = work->unk12[0];
            endData[2] = work->unkC[1];
            endData[3] = work->unk12[1];
            endData[4] = work->unkC[2];
            endData[5] = work->unk12[2];
            SNTEND_Start(endData);
            EDEF_EndEffectBreak();
            work->state = 0x29;
        }
        break;
    case 0x1F:
        if (SEM_GetSentoEnshutsuPlayStat() == 0) {
            SNTZENEIW_Close();
            SNTKOEIW_Close();
            SNTSTW_Close();
            GLB_DATA->unk225AE = 0;
            SEM_EndSentoEnshutsu();
            work->result = 5;
            work->state = 0x2A;
        }
        break;
    case 0x20:
        if (SEM_GetSentoEnshutsuPlayStat() == 0) {
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    j = GLB_DATA->unkB89[i];
                    GLB_DATA->unkB90[j].unk8 &= 0x41;
                    GLB_DATA->unkB90[j].unk1 = 10;
                    GLB_DATA->unkB90[j].unk6 &= 0x30;
                    if ((s16)GLB_DATA->unkB90[j].unk4 == 0) {
                        GLB_DATA->unkB90[j].unk8 &= 0xFFFFFFBF;
                        GLB_DATA->unkB90[j].unk4 = 1;
                    }
                }
            }
            SEM_EndSentoEnshutsu();
            SNTZENEIW_Close();
            SNTKOEIW_Close();
            SNTSTW_Close();
            work->state = 0x2A;
            work->result = 6;
        }
        break;
    case 0x29:
        if (SNTEND_IsEnd() == 1) {
            value = GLB_DATA->unk0;
            value += work->unk1C;
            if (value > 999998) {
                GLB_DATA->unk0 = 999999;
            } else {
                GLB_DATA->unk0 = value;
            }
            ComonNaibu_SetKakutokuExp(work->unk18);
            i = 0;
            do {
                if (work->unkC[i] == 0xFFFF) {
                    break;
                }
                item = work2->unkC[i];
                Naibu_ItemZogen(item, work->unk12[i]);
                if (GLB_DATA->unk22FC[item].unk1F == 2 && GLB_DATA->unkF6A8[GLB_DATA->unk22FC[item].unk20].unk0 == 0) {
                    for (j = 0; j < work->unk12[i]; j++) {
                        Naibu_SetStockUnitParts(-1, 9, item);
                    }
                }
                i++;
            } while (i < 3);
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    j = GLB_DATA->unkB89[i];
                    GLB_DATA->unkB90[j].unk8 &= 0x41;
                    GLB_DATA->unkB90[j].unk1 = 10;
                    GLB_DATA->unkB90[j].unk6 &= 0x30;
                    if ((s16)GLB_DATA->unkB90[j].unk4 == 0) {
                        GLB_DATA->unkB90[j].unk8 &= 0xFFFFFFBF;
                        GLB_DATA->unkB90[j].unk4 = 1;
                    }
                }
            }
            for (i = 0; i < 5; i++) {
                value = GLB_DATA->unk12F60[i].unk0;
                if (value != 0xFFFF) {
                    if (value < 0x100) {
                        EvtSetHairetsu(0x67, value, 1);
                    } else {
                        EvtSetHairetsu(0x68, value - 0x100, 1);
                    }
                }
            }
            work->result = 4;
            work->state = 0x2A;
        }
        break;
    case 0x2A:
        if ((value = SNTZENEIW_IsEnd()) == 1 && SNTKOEIW_IsEnd() == 1) {
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk1 = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk15;
                }
            }
            if (work->result == 5) {
                work->state = 0x2C;
            } else if (work->result == 6) {
                work->state = 0x2D;
            } else {
                work->state = 0x2B;
            }
        }
        break;
    case 0x2B:
        if (SEM_CheckEndSentoEnshutsu() == 1) {
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRV_FadeOut((s8)work->unk40, 15);
            }
            SEM_EndSentoEnshutsuCamera();
            work->state = 0x2E;
        }
        break;
    case 0x2C:
        if (SEM_CheckEndSentoEnshutsu() == 1) {
            SNDDRV_FadeOut((s8)work->unk40, 15);
            SEM_EndSentoEnshutsuCamera();
            GAMEOVER_End();
            work->state = 0x2E;
        }
        break;
    case 0x2D:
        if (SEM_CheckEndSentoEnshutsu() == 1) {
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk22878, 15);
            }
            if (EvtGetHairetsu(0x66, 1) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk2287C, 15);
            }
            SEM_EndSentoEnshutsuCamera();
            EDEF_EndEffectBreak();
            work->state = 0x2E;
        }
        break;
    case 0x2E:
        GLB_DATA->unk12F52 = 0;
        GLB_DATA->unk12F53 = 0xFF;
        GLB_DATA->unk12F5E = 0xFF;
        for (i = 0; i < 5; i++) {
            GLB_DATA->unk12F54[i] = 0xFFFF;
        }
        WINCMN_DelTexture();
        SND_StopAllSE();
        EVMF_ExitMsg();
        work->state = 0x2F;
        break;
    case 0x2F:
        if (sentoKekka != 2) {
            work->state = 0x30;
        } else {
            work->state = 0xFE;
        }
        break;
    case 0x30:
        if (func_0051D610(work, 1) == 4) {
            work->state = 0xFE;
        }
        break;
    case 0xFE:
        GLB_DATA->unk12F53 = 0xFF;
        break;
    }
}
