#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 unk9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; s32 unk54; u8 pad58[4]; f32 unk5C; s32 unk60; } SesUnitEffect;
typedef void (*SesModelCallback)(void);
typedef struct SesBattleInfo { u8 unk0; u8 unit; u8 target; u8 unk3; u16 unk4; u16 unk6; s16 unk8; u8 padA[2]; s32 unkC; u8 pad10[0x10]; s32 unk20; u32 unk24; } SesBattleInfo;
typedef struct SesSeSlot { s32 id; s32 owner; } SesSeSlot;
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesActionCmd { u16 flags; u16 type; s16 motion; u16 camera; u16 camTarget; u16 se; u16 seArg; u16 msg; } SesActionCmd;
typedef struct SesEffectFx { s8 kind; s8 delay; s8 arg; } SesEffectFx;
typedef struct SesEffectPattern { u8 time; u8 tekiScale; SesEffectFx fx[3]; } SesEffectPattern;
#define SES_MIKATA_MS(u) (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[u]].unk0])
#define SES_TEKI_MS(u) (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[(u) - 6].unk0].unk2])
typedef struct SesFloorPos { f32 x; f32 z; } SesFloorPos;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern s32 D_005DEFB8[11];
extern u8 D_005E1C78[];
extern B3dV3d D_005950C0[11];
extern SesFloorPos D_00595148[][5];
extern SesSeSlot D_005E0EB8[4];
extern u8 D_005E1118;
extern u8 D_005E1119;
extern u8 D_005E111A;
extern u8 D_005E1120[100];
extern SesActionNode D_005E1188[100];
extern u16 D_0059B960[];
extern SesActionCmd D_0059B9E0[];
extern SesEffectPattern D_0059BF90[];
extern SesEffectPattern D_0059C380[];
extern SesEffectPattern D_0059A1EC[];
extern s16 D_00595E00[];
extern s16 D_00596050[];
extern SesFadeFlag D_00595750[][3];
extern SesFadeFlag D_00595BB0[][3];
extern SesLink D_005954F0[];
extern u8 D_005960F0[];
extern SesLink D_005962F8[][34];
extern u8 D_00596148[];
extern s8 D_005960A0[];
extern s16 D_0059C7F8[][2];
extern u8 D_0059C848[];
extern u8 D_0059C850[];
extern u8 D_005E1C83;
extern u8 D_005E1C84;
extern u8 D_005E1C86;
extern u8 D_005E1C87;
extern u8 D_005E1C88;
extern f32 sesPlaySpeed;
extern f32 acosf(f32 x);
extern void func_00536820(u16 id, u16 value);
extern void func_00536938(u32 startType, u32 stopType, u16 time, u16 delay);
extern void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3);
extern void func_0053D708(u8 unit, u8 motion);
extern s32 func_0053D788(u8 unit, u8 hold, u8 arg2, u8 arg3);
extern s32 func_0053D8D8(u8 id);
extern u16 func_0053D9F8(u8 unit, u16 tech, u16 sub);
extern void func_0053E4B0(u8 unit, u8 target, u8 kind, u8 delay, u8 arg4);
extern void func_0053E708(u8 unit, u8 target, u8 kind, u16 duration);
extern void func_0053EB28(u8 slot, u8 mode);
extern void func_0053EE98(s32 modelID);
extern s32 func_00553460(u8 unit, u8 kind);
extern void SEC_StartCameraVibration(s32 time);
extern void SEC_StartEnshutsuCamera(u16 camNo, u16 unit, u16 target, s16 tech, s32 mode);
extern void SEF_DamageNumDisp(u8 unit, u16 type, s16 value, u8 delay, u8 index);
extern void SEF_FuncDelete(u8 no);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
extern s32 SEF_FuncRgst2(u16 kind, u8 unit, u8 target, u16 arg3, f32 *scale, u8 *color, u16 pattern, u16 delay, s16 arg8);
extern void SEF_WeaponDispChange(u8 unit, u16 weapon, s32 arg2, s32 arg3, s32 arg4);
extern void SES_ClearModelCallback(u8 slot, u8 index);
extern s32 SES_GetModelID(u8 slot);
extern void SES_GetModelPosition(u8 slot, B3dV3d *out);
extern u8 SES_SetModelCallback(u8 slot, SesModelCallback callback);
extern void SES_SetModelStatusPosition(u8 mode);
extern void SNTANALYSE_Start(u8 unit);
extern void SNTANALYSEW_SetCharaStatus(s32 id, s8 *list);
extern void SNTANALYSEW_SetEnemyEN(u8 id, s8 en);
extern void SNTANALYSEW_SetEnemyHP(u8 id, s32 hp);
extern void SNTANALYSEW_SetMSStatus(s32 id, s8 *list);
extern void SNTSTW_SetMSStatus(s32 id, s8 *list);
extern void SNTZENEIW_ChangeCharge(s32 id, s16 charge);
extern void SNTZENEIW_ChangeHP(s32 id, s16 hp);
extern void SNTZENEIW_ChangeTP(s32 id, s16 tp);
extern void SNTZENEIW_SetCharaStatus(s32 id, s8 *list);
extern void SNTZENEIW_SetMSStatus(s32 id, s8 *list);
extern void INFOW_Close(void);
/* code */
/* Battle action node: runs one unit's performance step (camera, sound, effects, motion, damage numbers,
 * status windows), waits for it to finish and then unlinks the node from the action queue. */
void func_0053FAD0(u8 no)
{
    s8 msList[16];
    s8 charaList[16];
    s16 dmg[12];
    B3dV3d dirA;
    B3dV3d dirB;
    f32 scale[3];
    B3dV3d tmp;
    u8 color[4];
    s32 args[1];
    s32 i;
    u8 slot;
    s32 j;
    s32 h;
    s32 isTeki;
    s32 multi;
    u8 delay;
    u8 interval;
    u8 lastRnd;
    u16 type;
    s32 dmgSum;
    s32 dmgCnt;
    SesEffectPattern *pat;
    SesActionCmd *cmd;
    SesEnshutsuEntry *entry;
    SesActionNode *node;
    SesUnitEffect *eff;
    SesUnitEffect *unitEff;
    GlbRec1BAE8 *tms;
    GlbRecBFA8 *item;
    B3dModel *model;
    B3dModel *model2;
    B3dModel *shadow;
    B3dRwMatrix *mat;
    SesActionNode *p;
    u16 camera;
    u8 camTarget;
    s8 camMode;
    u8 attacker;
    u8 prevUnit;
    u8 hits;
    u8 count;
    u8 reps;
    u8 frames;
    u8 rnd;
    s32 variant;
    s8 motion;
    s32 mode;
    s32 adj;
    u16 se;
    s16 base;
    s16 rest;
    u32 bit;
    u8 n;
    u8 side;
    u8 nChara;
    u8 st;
    s32 done;
    s32 zero = 0;
    f32 ang;
    void *sndAddr;
    u8 msKind;
    u16 motionNo;
    SesModelEntry *ent;
    B3dV3d *pos;
    B3dV3d *pos1;
    B3dV3d *pos2;

    node = &D_005E1188[no];
    eff = &D_005DE7D8[node->unit];
    cmd = &D_0059B9E0[((u8 *)D_0059B960)[node->kind]];
    entry = (SesEnshutsuEntry *)&D_005DFD28[node->entryNo];
    switch (node->unk1) {
    case 0:
        eff->unk54 = 0;
        if (node->startFrame > 0.0f) {
            node->startFrame -= sesPlaySpeed;
            return;
        }
        camera = cmd->camera;
        if (D_005E1C83 == 1 && ((cmd->flags & 5) || node->kind == 0x27 || node->kind == 0x1D)) {
            camera = 0xFFFF;
        } else if (D_005E1C83 == 0
                   && ((cmd->flags & 5) || node->kind == 0x27
                       || (node->kind == 0x1D && D_005DFD28[node->entryNo - 1].unk4 != 4
                           && D_005DFD28[node->entryNo - 1].unk4 != 0x6F && D_005DFD28[node->entryNo - 1].unk4 != 5))) {
            camera = 0x18;
            if (D_005DFD28[node->entryNo - 1].unk4 >= 0x6B && D_005DFD28[node->entryNo - 1].unk4 <= 0x6D) {
                camera = 0x29;
            }
            prevUnit = D_005DFD28[node->entryNo - 1].unit;
            if (prevUnit < 6) {
                i = 0;
                do {
                    if (SES_MIKATA_MS(prevUnit).unk22[i].type == 0) {
                        SEF_WeaponDispChange(prevUnit, GLB_DATA->unk22FC[SES_MIKATA_MS(prevUnit).unk22[i].part].unk20, 1, 0, 1);
                        break;
                    }
                    i++;
                } while (i < 6);
                if (i == 6) {
                    SEF_WeaponDispChange(prevUnit, 0xFFFF, 1, 0, 1);
                }
            } else if (func_0053D8D8(prevUnit) != 2) {
                i = 0;
                do {
                    if (SES_TEKI_MS(prevUnit).unk22[i].type == 0) {
                        SEF_WeaponDispChange(prevUnit, GLB_DATA->unk22FC[SES_TEKI_MS(prevUnit).unk22[i].part].unk20, 1, 0, 1);
                        break;
                    }
                    i++;
                } while (i < 6);
                if (i == 6) {
                    SEF_WeaponDispChange(prevUnit, 0xFFFF, 1, 0, 1);
                }
            }
            if (prevUnit < 6 || func_0053D8D8(prevUnit) != 2) {
                isTeki = 0;
            } else {
                isTeki = 1;
            }
            func_0053C930(prevUnit, D_0059C7F8[0][isTeki], 1, 0xFF);
        } else if (node->kind == 0x1D && D_005DFD28[node->entryNo - 1].unk4 == 5) {
            camera = 0xFFFF;
        } else if (node->kind == 0x6E) {
            if (!((D_005DFD28[node->entryNo - 1].unk4 >= 0x12 && D_005DFD28[node->entryNo - 1].unk4 <= 0x13)
                  || D_005DFD28[node->entryNo - 1].unk4 == 0x17 || D_005DFD28[node->entryNo - 1].unk4 == 0x45
                  || D_005DFD28[node->entryNo - 1].unk4 == 0x28
                  || (D_005DFD28[node->entryNo - 2].unk4 == 4 && D_005DFD28[node->entryNo - 1].unk4 == 0x1D))) {
                camera = 7;
                model = B3D_GetModel(D_005DF058[node->unit].modelID);
                if (!(model->unkE & 1)) {
                    model->unkE |= 1;
                    model2 = B3D_GetModel(D_005DEFB8[node->unit]);
                    model2->unkE |= 1;
                    func_0053EB28(node->unit, 1);
                    if ((eff->flags & 1) && eff->effect[0] == 0xFF) {
                        eff->effect[0] = SEF_FuncRgst(0x1E, node->unit, node->unit, 0, 0, 0, -1);
                    }
                    if ((eff->flags & 2) && eff->effect[1] == 0xFF) {
                        eff->effect[1] = SEF_FuncRgst(0x1F, node->unit, node->unit, 0, 0, 0, -1);
                    }
                    if ((eff->flags & 4) && !(eff->flags & 2) && eff->effect[2] == 0xFF) {
                        eff->effect[2] = SEF_FuncRgst(0x20, node->unit, node->unit, 0, 0, 0, -1);
                    }
                    if (node->unit < 6) {
                        i = 0;
                        do {
                            if (SES_MIKATA_MS(node->unit).unk22[i].type == 0) {
                                SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[SES_MIKATA_MS(node->unit).unk22[i].part].unk20, 1, 0, 1);
                                break;
                            }
                            i++;
                        } while (i < 6);
                        if (i == 6) {
                            SEF_WeaponDispChange(node->unit, 0xFFFF, 1, 0, 1);
                        }
                    } else if (func_0053D8D8(node->unit) != 2) {
                        i = 0;
                        do {
                            if (SES_TEKI_MS(node->unit).unk22[i].type == 0) {
                                SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[SES_TEKI_MS(node->unit).unk22[i].part].unk20, 1, 0, 1);
                                break;
                            }
                            i++;
                        } while (i < 6);
                        if (i == 6) {
                            SEF_WeaponDispChange(node->unit, 0xFFFF, 1, 0, 1);
                        }
                    }
                    camera = 0x29;
                }
            } else {
                camera = cmd->camera;
            }
        } else if ((node->kind == 0x17 || node->kind == 0x2D) && func_00553460(node->target, 1) == 1) {
            camera = 0x13;
        } else {
            camera = cmd->camera;
        }
        if (D_005E1C84 == 1) {
            SEC_SetCommandCamera();
            D_005E1C84 = 0;
        } else if (camera != 0xFFFF) {
            if (cmd->camTarget == 1) {
                camTarget = node->target;
            } else if (cmd->camTarget == 2) {
                if (node->unit <= 5) {
                    camTarget = 0xB;
                } else {
                    camTarget = 0xC;
                }
            } else if (cmd->camTarget == 3) {
                camTarget = node->target;
            }
            camMode = entry->unk0 & 1;
            if (entry->unk0 & 2) {
                camMode |= 2;
            }
            SEC_StartEnshutsuCamera(camera, node->unit, camTarget, (u16)node->unk6, camMode);
        }
        if (cmd->se == 0xFFFF) {
        } else if (cmd->se == 0xFFFE) {
            if (((u16)node->unk6 >= 0x28 && (u16)node->unk6 <= 0x2B) || (u16)node->unk6 == 0x42) {
            } else if (D_00595E00[(u16)node->unk6] >= 1000) {
                se = D_00595E00[(u16)node->unk6] - 1000;
                if (D_005E0EB8[0].id == se && D_005E0EB8[0].owner == node->unit) {
                    sndAddr = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
                    if (SNDDRV_RegistSndData_USR(D_005E0EB8[0].id, (u32)sndAddr, 0) == 0) {
                        SNDDRV_StartSound(D_005E0EB8[0].id);
                    }
                } else if (D_005E0EB8[1].id == se && D_005E0EB8[1].owner == node->unit) {
                    sndAddr = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
                    if (SNDDRV_RegistSndData_USR(D_005E0EB8[1].id, (u32)sndAddr, 0) == 0) {
                        SNDDRV_StartSound(D_005E0EB8[1].id);
                    }
                }
            } else {
                func_00536820(D_00595E00[(u16)node->unk6], cmd->seArg);
            }
        } else if (cmd->se == 0xFFFD) {
            if (D_00596050[(u16)node->unk6 - 0x354] >= 1000) {
                se = D_00596050[(u16)node->unk6 - 0x354] - 1000;
                if (D_005E0EB8[0].id == se && D_005E0EB8[0].owner == node->unit) {
                    sndAddr = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
                    if (SNDDRV_RegistSndData_USR(D_005E0EB8[0].id, (u32)sndAddr, 0) == 0) {
                        SNDDRV_StartSound(D_005E0EB8[0].id);
                    }
                } else if (D_005E0EB8[1].id == se && D_005E0EB8[1].owner == node->unit) {
                    sndAddr = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
                    if (SNDDRV_RegistSndData_USR(D_005E0EB8[1].id, (u32)sndAddr, 0) == 0) {
                        SNDDRV_StartSound(D_005E0EB8[1].id);
                    }
                }
            } else {
                func_00536820(D_00596050[(u16)node->unk6 - 0x354], cmd->seArg);
            }
        } else if (cmd->se == 0x11E) {
            item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(u16)node->unk6 & 0x7FFF].unk20];
            switch (item->unkF) {
            case 0:
            case 27:
            case 28:
            case 35:
                func_00536820(0x11E, cmd->seArg);
                break;
            case 1:
            case 2:
                func_00536820(0x11B, cmd->seArg);
                break;
            case 3:
                func_00536820(0x11C, cmd->seArg);
                break;
            case 4:
                func_00536820(0x12E, cmd->seArg);
                break;
            }
        } else if (cmd->se == 0x119) {
            delay = cmd->seArg;
            if (cmd->flags & 5) {
                item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(u16)node->unk6 & 0x7FFF].unk20];
                attacker = D_005DFD28[node->entryNo - 1].unit;
                hits = item->unk1A;
                if (D_005DFD28[node->entryNo - 1].unk4 >= 0x6B && D_005DFD28[node->entryNo - 1].unk4 <= 0x6D) {
                    hits = 1;
                }
                if (attacker < 6 || func_0053D8D8(attacker) != 2) {
                    motionNo = func_0053D9F8(attacker, (u16)node->unk6, 0);
                    interval = D_005954F0[D_00595750[motionNo][1].unk2].unk0;
                } else {
                    tms = &SES_TEKI_MS(attacker);
                    if (tms->unk22[0].type == 0) {
                        adj = 1;
                    } else {
                        adj = 0;
                    }
                    for (i = 0; i < 6; i++) {
                        if (tms->unk22[i].part == ((u16)node->unk6 & 0x7FFF)) {
                            break;
                        }
                    }
                    motionNo = i + 14 - adj;
                    msKind = D_005960F0[tms->unk3A[0] - 0x10C];
                    interval = D_005962F8[msKind][D_00595BB0[motionNo][1].unk2].unk0;
                }
                for (i = 0; i < hits; i++) {
                    if (!(item->unk14 & 0x1F)) {
                        func_00536820(0x11A, delay);
                    } else {
                        func_00536820(cmd->se, delay);
                    }
                    delay += interval;
                }
            } else {
                item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(u16)node->unk6 & 0x7FFF].unk20];
                if (!(item->unk14 & 0x1F)) {
                    func_00536820(0x11A, cmd->seArg);
                } else {
                    func_00536820(cmd->se, cmd->seArg);
                }
            }
        } else {
            func_00536820(cmd->se, cmd->seArg);
        }
        if (cmd->flags & 0xE0) {
            scale[0] = scale[1] = scale[2] = 1.0f;
            color[0] = color[1] = color[2] = color[3] = 0xFF;
            interval = 0;
            delay = 0;
            lastRnd = 0;
            rnd = 0;
            variant = 0;
            hits = 1;
            if (cmd->flags & 0x40) {
                pat = &D_0059C380[(u16)node->unk6];
            } else if (cmd->flags & 0x80) {
                pat = &D_0059A1EC[(u16)node->unk6];
            } else {
                pat = &D_0059BF90[((u8 *)D_0059B960)[node->kind]];
                if (cmd->flags & 0x200) {
                    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(u16)node->unk6 & 0x7FFF].unk20];
                    scale[0] = scale[1] = (s16)item->unk18 / 10.0f;
                    scale[2] = 1.0f;
                }
                if (cmd->flags & 5) {
                    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(u16)node->unk6 & 0x7FFF].unk20];
                    attacker = D_005DFD28[node->entryNo - 1].unit;
                    hits = item->unk1A;
                    if (D_005DFD28[node->entryNo - 1].unk4 >= 0x6B && D_005DFD28[node->entryNo - 1].unk4 <= 0x6D) {
                        hits = 1;
                    }
                    if (attacker < 6 || func_0053D8D8(attacker) != 2) {
                        motionNo = func_0053D9F8(attacker, (u16)node->unk6, 0);
                        interval = D_005954F0[D_00595750[motionNo][1].unk2].unk0;
                    } else {
                        tms = &SES_TEKI_MS(attacker);
                        if (tms->unk22[0].type == 0) {
                            adj = 1;
                        } else {
                            adj = 0;
                        }
                        for (i = 0; i < 6; i++) {
                            if (tms->unk22[i].part == ((u16)node->unk6 & 0x7FFF)) {
                                break;
                            }
                        }
                        motionNo = i + 14 - adj;
                        msKind = D_005960F0[tms->unk3A[0] - 0x10C];
                        interval = D_005962F8[msKind][D_00595BB0[motionNo][1].unk2].unk0;
                    }
                    variant = 1;
                } else {
                    if (node->kind >= 0x4F && node->kind <= 0x51) {
                        variant = 1;
                    }
                }
            }
            if (pat->tekiScale == 1 && node->unit >= 6) {
                scale[0] = scale[1] = scale[2] = SES_TEKI_MS(node->unit).unk20 / 10.0f;
            }
            for (i = 0; i < 3 && pat->fx[i].kind != -1; i++) {
                for (h = 0; h < hits; h++) {
                    if (variant == 1) {
                        do {
                            rnd = D_0059C850[((RND_Godo0() >> 8) * 15) >> 24];
                        } while (rnd == lastRnd);
                        lastRnd = rnd;
                    }
                    SEF_FuncRgst2(pat->fx[i].kind + variant, node->unit, node->target, 0, scale, color, rnd,
                                  pat->fx[i].delay + delay, pat->fx[i].arg);
                    delay += interval;
                }
            }
        } else {
            pat = &D_0059BF90[((u8 *)D_0059B960)[node->kind]];
        }
        if (cmd->type == 2) {
            if (node->unit >= 6 && (SES_TEKI_MS(node->unit).unk12 & 1)) {
                eff->unk5C = 30.0f;
                eff->unk0 |= 0x80;
            } else {
                if (node->unit >= 6 && SES_TEKI_MS(node->unit).unk20 >= 0xB) {
                    if (func_0053D8D8(node->unit) != 2) {
                        eff->unk5C = 51.0f;
                    } else {
                        tms = &SES_TEKI_MS(node->unit);
                        msKind = D_005960F0[tms->unk3A[0] - 0x10C];
                        eff->unk5C = D_005962F8[msKind][D_00595BB0[7][0].unk2].unk0;
                        func_0053E708(node->unit, node->target, 0xB, eff->unk5C - 8.0f);
                    }
                } else {
                    if ((node->kind >= 0x33 && node->kind <= 0x34) || node->kind == 0x43 || node->kind == 0x44) {
                        eff->unk5C = D_0059C848[(RND_Godo0() >> 30) + 1];
                    } else if (cmd->flags & 2) {
                        eff->unk5C = 31.0f;
                    } else if (cmd->flags & 4) {
                        eff->unk5C = 11.0f;
                    } else {
                        eff->unk5C = D_0059C848[(RND_Godo0() >> 30) + 1];
                    }
                }
                eff->unk60 = 0;
            }
            D_005E1C78[node->unit] |= 0x80;
        } else {
            eff->unk5C = pat->time;
        }
        if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
            isTeki = 0;
        } else {
            isTeki = 1;
        }
        if (cmd->motion >= 0) {
            if (cmd->type == 8) {
                if (D_005E0CE0[node->unit] == 1) {
                    if (node->kind < 0x27 || node->kind > 0x29) {
                        motion = 2;
                    } else {
                        motion = cmd->motion;
                    }
                } else if (D_005E0CE0[node->unit] == 2) {
                    if (node->kind < 0x27 || node->kind > 0x29) {
                        motion = 5;
                    } else {
                        motion = cmd->motion;
                    }
                } else {
                    motion = cmd->motion;
                }
            } else if (cmd->motion == 10) {
                motion = -1;
                if (D_005E1C78[node->unit] & 1) {
                    D_005E1C78[node->unit] = 0;
                    motion = cmd->motion;
                }
            } else if (node->kind != 1 && cmd->motion == 0) {
                if ((D_005E0CE0[node->unit] < 1 || D_005E0CE0[node->unit] > 2) && !(D_005E1C78[node->unit] & 1)) {
                    motion = cmd->motion;
                } else {
                    motion = -1;
                }
            } else if (cmd->type == 2 && (eff->unk0 & 0x80)) {
                if (node->kind != 0x2D && node->kind != 0x43 && node->kind != 0x44) {
                    motion = 8;
                    if (D_005E0CE0[node->unit] == 1) {
                        motion = 2;
                    }
                } else {
                    motion = -1;
                    eff->unk5C = 1.0f;
                }
            } else if (entry->unkC == 25000 || (node->kind == 1 && !(eff->flags & 0xA) && eff->unkC == 7)) {
                motion = -1;
            } else {
                motion = cmd->motion;
            }
            if (motion != -1) {
                if (cmd->flags & 1) {
                    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(u16)node->unk6 & 0x7FFF].unk20];
                    attacker = D_005DFD28[node->entryNo - 1].unit;
                    hits = item->unk1A;
                    if (D_005DFD28[node->entryNo - 1].unk4 >= 0x6B && D_005DFD28[node->entryNo - 1].unk4 <= 0x6D) {
                        hits = 1;
                    }
                    if (attacker < 6 || func_0053D8D8(attacker) != 2) {
                        motionNo = func_0053D9F8(attacker, (u16)node->unk6, 0);
                        interval = D_005954F0[D_00595750[motionNo][1].unk2].unk0;
                    } else {
                        tms = &SES_TEKI_MS(attacker);
                        if (tms->unk22[0].type == 0) {
                            adj = 1;
                        } else {
                            adj = 0;
                        }
                        for (i = 0; i < 6; i++) {
                            if (tms->unk22[i].part == ((u16)node->unk6 & 0x7FFF)) {
                                break;
                            }
                        }
                        motionNo = i + 14 - adj;
                        msKind = D_005960F0[tms->unk3A[0] - 0x10C];
                        interval = D_005962F8[msKind][D_00595BB0[motionNo][1].unk2].unk0;
                    }
                    if (isTeki == 0) {
                        frames = D_005954F0[D_00595750[D_0059C7F8[motion][0]][0].unk2].unk0;
                    } else {
                        tms = &SES_TEKI_MS(node->unit);
                        msKind = D_005960F0[tms->unk3A[0] - 0x10C];
                        frames = D_005962F8[msKind][D_00595BB0[D_0059C7F8[motion][isTeki]][0].unk2].unk0;
                    }
                    hits = hits * interval;
                    reps = hits / frames;
                    if (frames / 3 < hits % frames) {
                        reps++;
                    }
                    if (item->unk1A < reps) {
                        reps = item->unk1A;
                    }
                    func_0053C930(node->unit, D_0059C7F8[motion][isTeki], reps, 0xFF);
                    eff->unk5C = hits + 10;
                    if (eff->unk5C < 15.0f) {
                        eff->unk5C = 15.0f;
                    }
                } else {
                    func_0053C930(node->unit, D_0059C7F8[motion][isTeki], 1, 0xFF);
                    if ((u8)(motion - 0x10) < 2) {
                        SEF_WeaponEraseCustomMS(node->unit, 0);
                    }
                }
            }
        }
        if (zero == 1 || node->kind == 0x1D || (cmd->type != 3 && entry->unkC == 25000)
            || (D_005E0CE0[node->unit] == 2 && (cmd->type == 8 || cmd->type == 2))) {
            scale[0] = scale[1] = scale[2] = 1.0f;
            color[0] = color[1] = color[2] = color[3] = 0xFF;
            if (node->unit >= 6) {
                scale[0] = scale[1] = scale[2] = SES_TEKI_MS(node->unit).unk20 / 10.0f;
            }
            SEF_FuncRgst2(0x38, node->unit, node->target, 0, scale, color, 0, 0, 1);
            func_00536820(0x13D, 1);
            eff->unk5C = 30.0f;
        }
        if (node->kind != 1 && node->kind != 0x1D && node->kind != 0x49 && node->kind != 0x5C && node->kind != 0x1C) {
            if (cmd->flags & 0x400) {
                if (node->unit < 6) {
                    SNTZENEIW_ChangeHP(node->unit, entry->unk14);
                } else {
                    SNTANALYSEW_SetEnemyHP(node->unit, entry->unk14);
                }
            }
            if ((cmd->flags & 0x800) && node->unit < 6) {
                SNTZENEIW_ChangeTP(node->unit, entry->unk18);
            }
            if (node->kind != 0x4D) {
                if (node->unit < 6) {
                    SNTZENEIW_ChangeCharge(node->unit, (s8)entry->charge);
                } else {
                    SNTANALYSEW_SetEnemyEN(node->unit, (s8)entry->charge);
                }
            }
            if (entry->unk24 != 0xFFFFFFFF) {
                bit = 1;
                nChara = 0;
                count = 0;
                for (n = 0; n < 32; n++, bit <<= 1) {
                    if (entry->unk24 & bit) {
                        if (n < 21) {
                            msList[count++] = D_005960A0[n];
                        } else {
                            charaList[nChara++] = D_005960A0[n];
                        }
                    }
                }
                charaList[nChara] = -1;
                msList[count] = -1;
                if (node->unit < 6) {
                    SNTZENEIW_SetMSStatus(node->unit, msList);
                    SNTSTW_SetMSStatus(node->unit, msList);
                    SNTZENEIW_SetCharaStatus(node->unit, charaList);
                } else {
                    SNTANALYSEW_SetMSStatus(node->unit, msList);
                    SNTANALYSEW_SetCharaStatus(node->unit, charaList);
                }
            }
        }
        if (node->kind == 0x20 || node->kind == 0x31 || node->kind == 0x32 || node->kind == 0x21 || node->kind == 0x33 || node->kind == 0x34
            || node->kind == 0x30 || node->kind == 0x3B || node->kind == 0x3C || node->kind == 0x2E || node->kind == 0x39 || node->kind == 0x3A
            || node->kind == 0x23 || node->kind == 0x37 || node->kind == 0x38 || node->kind == 0x26 || node->kind == 0x3F || node->kind == 0x40) {
            D_005E1C86++;
            if (entry->unkC == 15000 || entry->unkC == 20000) {
                D_005E1C87++;
            }
        }
        dmgSum = 0;
        dmgCnt = 0;
        if ((cmd->flags & 0x100) && entry->unkC != 15000 && entry->unkC != 20000) {
            hits = 1;
            interval = 0;
            delay = 1;
            multi = 0;
            for (i = 0; i < 12; i++) {
                dmg[i] = 0;
            }
            if (entry->unk1C != 0) {
                count = 0;
                for (bit = 1, n = 0; n < 32; n++, bit <<= 1) {
                    if (entry->unk1C & bit) {
                        count++;
                    }
                }
                multi = count >= 2;
                if (node->kind == 0x23) {
                    if ((u16)entry->unk6 == 0x3F) {
                        hits = 0;
                    }
                }
            }
            if (zero == 1 || entry->unkC == 25000 || node->kind == 0x1D) {
                type = 1;
                delay = 8;
            } else if (entry->unkC == 10000) {
                type = 4;
                delay = 8;
            } else if (node->kind == 0x6E) {
                type = 0x13;
                dmg[0] = entry->unkC;
            } else if (node->kind >= 0x27 && node->kind <= 0x29) {
                type = 2;
                delay = 8;
            } else if (cmd->type == 8 || cmd->type == 2) {
                if (D_005E0CE0[node->unit] == 2) {
                    type = 1;
                } else {
                    type = (entry->unk0 & 1) ? 0 : 0x4000;
                    if (cmd->flags & 5) {
                        item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(u16)node->unk6 & 0x7FFF].unk20];
                        attacker = D_005DFD28[node->entryNo - 1].unit;
                        hits = item->unk1A;
                        if (D_005DFD28[node->entryNo - 1].unk4 >= 0x6B && D_005DFD28[node->entryNo - 1].unk4 <= 0x6D) {
                            hits = 1;
                        }
                        if (attacker < 6 || func_0053D8D8(attacker) != 2) {
                            motionNo = func_0053D9F8(attacker, (u16)node->unk6, 0);
                            interval = D_005954F0[D_00595750[motionNo][1].unk2].unk0;
                        } else {
                            tms = &SES_TEKI_MS(attacker);
                            if (tms->unk22[0].type == 0) {
                            adj = 1;
                        } else {
                            adj = 0;
                        }
                            for (i = 0; i < 6; i++) {
                                if (tms->unk22[i].part == ((u16)node->unk6 & 0x7FFF)) {
                                    break;
                                }
                            }
                            motionNo = i + 14 - adj;
                            msKind = D_005960F0[tms->unk3A[0] - 0x10C];
                            interval = D_005962F8[msKind][D_00595BB0[motionNo][1].unk2].unk0;
                        }
                        rest = 0;
                        base = ((entry->unkC < 0) ? -entry->unkC : entry->unkC) / hits;
                        for (i = 0; i < hits; i++) {
                            dmg[i] = ((RND_Godo0() >> 8) * (base / 4)) >> 24;
                            if ((s32)RND_Godo0() >= 0) {
                                rest -= dmg[i];
                                dmg[i] = base - dmg[i];
                            } else {
                                rest += dmg[i];
                                dmg[i] = base + dmg[i];
                            }
                        }
                        rest += entry->unkC % hits;
                        while (rest != 0) {
                            if (rest < 0) {
                                dmg[((RND_Godo0() >> 8) * hits) >> 24]++;
                                rest++;
                            } else {
                                dmg[((RND_Godo0() >> 8) * hits) >> 24]--;
                                rest--;
                            }
                        }
                        for (i = 0; i < hits; i++) {
                            dmg[i] = -dmg[i];
                        }
                    } else {
                        dmg[0] = entry->unkC;
                    }
                    if (node->kind != 0x20 && node->kind != 0x31 && node->kind != 0x32 && node->kind != 0x21 && node->kind != 0x33 && node->kind != 0x34) {
                        multi = 1;
                    }
                    if (node->kind == 0x32 || node->kind == 0x34) {
                        j = node->entryNo - 1;
                        while (1) {
                            if (D_005DFD28[j].unk4 == 0x31 || D_005DFD28[j].unk4 == 0x33) {
                                if (D_005DFD28[j].unkC < 0) {
                                    dmgSum += D_005DFD28[j].unkC;
                                    dmgCnt++;
                                }
                                j--;
                            } else {
                                break;
                            }
                        }
                        if (entry->unkC < 0) {
                            dmgSum += entry->unkC;
                            dmgCnt++;
                        }
                    } else if (node->kind != 0x31 && node->kind != 0x33) {
                        dmgSum = entry->unkC;
                        dmgCnt = 1;
                    }
                }
            } else {
                if (entry->unk10 > 0) {
                    dmg[0] = entry->unk10;
                    type = 0x16;
                } else if ((s8)entry->unk12 > 0) {
                    dmg[0] = (s8)entry->unk12;
                    type = 0x17;
                } else {
                    type = 0x15;
                    dmg[0] = entry->unkC;
                }
                if (node->kind < 0x7C || node->kind > 0x7E) {
                    delay = 8;
                }
            }
            if (entry->unk1C != 0 && type != 0x13 && multi == 0) {
                if (entry->unk1C & 1) {
                    type = 0xB;
                } else if (entry->unk1C & 2) {
                    type = 0xC;
                } else if (entry->unk1C & 4) {
                    type = 0xD;
                } else if (entry->unk1C & 8) {
                    type = 1;
                    delay = 0x1E;
                } else if (entry->unk1C & 0x10) {
                    type = 1;
                    delay = 0x1E;
                } else if (entry->unk1C & 0x20) {
                    type = 1;
                    delay = 0x1E;
                } else if (entry->unk1C & 0x180) {
                    type = 5;
                    delay = 0x1E;
                } else if (entry->unk1C & 0x600) {
                    type = 6;
                    delay = 0x1E;
                } else if (entry->unk1C & 0x1800) {
                    type = 7;
                    delay = 0x1E;
                } else if (entry->unk1C & 0x6000) {
                    type = 8;
                    delay = 0xA;
                } else if (entry->unk1C & 0x18000) {
                    type = 9;
                    delay = 0xA;
                } else if (entry->unk1C & 0x60000) {
                    type = 0xA;
                    delay = 0xA;
                } else if (entry->unk1C & 0x200000) {
                    type = 0xE;
                    delay = 0xA;
                } else if (entry->unk1C & 0x400000) {
                    type = 0x10;
                    delay = 0xA;
                } else if (entry->unk1C & 0x800000) {
                    type = 0xF;
                    delay = 0xA;
                } else if (entry->unk1C & 0x3000000) {
                    type = 0x11;
                    delay = 0xA;
                } else if (entry->unk1C & 0x20000000) {
                    type = 1;
                    delay = 0x1E;
                }
            }
            if (entry->unk20 != 0 && type != 1) {
                delay = 0x1E;
                type = 0x12;
                if (node->kind == 0x4B) {
                    type = 0x14;
                }
            }
            for (i = 0; i < hits; i++) {
                if (i > 0 && (type == 0 || type == 0xB || type == 0xC || type == 0xD || type == 0xE || type == 0x10
                              || type == 0xF || type == 0x11)) {
                    type = 0x2000;
                }
                SEF_DamageNumDisp(node->unit, type, dmg[i], delay, i);
                delay += interval;
            }
            if (entry->unk1C != 0 && multi == 1) {
                delay = 10;
                bit = 1;
                count = 0;
                for (n = 0; n < 32; n++, bit <<= 1) {
                    if (entry->unk1C & bit) {
                        if (bit & 1) {
                            type = 0xB;
                        } else if (bit & 2) {
                            type = 0xC;
                        } else if (bit & 4) {
                            type = 0xD;
                        } else if (bit & 0x180) {
                            type = 5;
                        } else if (bit & 0x600) {
                            type = 6;
                        } else if (bit & 0x1800) {
                            type = 7;
                        } else if (bit & 0x6000) {
                            type = 8;
                        } else if (bit & 0x18000) {
                            type = 9;
                        } else if (bit & 0x60000) {
                            type = 0xA;
                        } else if (bit & 0x200000) {
                            type = 0xE;
                        } else if (bit & 0x400000) {
                            type = 0x10;
                        } else if (bit & 0x800000) {
                            type = 0xF;
                        } else if (bit & 0x3000000) {
                            type = 0x11;
                        } else {
                            type = 0;
                        }
                        if (type != 0) {
                            type |= 0x8000;
                            SEF_DamageNumDisp(node->unit, type, 0, delay, count);
                            delay += 2;
                            count++;
                        }
                    }
                }
            }
            if ((cmd->flags & 4) && eff->unk5C + 10.0f <= delay) {
                if (delay < 0x33) {
                    eff->unk5C = delay;
                } else {
                    eff->unk5C = 51.0f;
                }
            }
        }
        if (dmgCnt > 0) {
            INFOW_Open(-1, NULL);
            D_005E1C88 = 1;
            if (dmgCnt >= 2) {
                INFOW_SetDamageMessage(1, dmgSum / dmgCnt);
            } else {
                INFOW_SetDamageMessage(0, dmgSum);
            }
        }
        if (cmd->msg != 0xFFFE && cmd->msg != 0xFFFF) {
            st = entry->unk3;
            if (st & 0xF) {
                if (st & 1) {
                    INFOW_Open(0x66, NULL);
                } else if (st & 2) {
                    INFOW_Open(0x67, NULL);
                } else if (st & 4) {
                    INFOW_Open(0x68, NULL);
                } else if (st & 8) {
                    INFOW_Open(0x69, NULL);
                }
            } else {
                args[0] = (u16)node->unk6 & 0x7FFF;
                INFOW_Open(cmd->msg, args);
            }
        } else {
            if ((node->kind == 0x20 || node->kind == 0x32 || node->kind == 0x21 || node->kind == 0x34 || node->kind == 0x30 || node->kind == 0x3C
                 || node->kind == 0x23 || node->kind == 0x38 || node->kind == 0x26 || node->kind == 0x40)
                && D_005E1C86 != 0 && D_005E1C87 != 0 && D_005E1C86 == D_005E1C87) {
                if (entry->unkC == 15000) {
                    args[0] = 0;
                    INFOW_Open(0x6B, args);
                } else if (entry->unkC == 20000) {
                    args[0] = 0;
                    INFOW_Open(0x6C, args);
                }
                D_005E1C88 = 1;
            }
        }
        if (node->kind != 0x6E && D_005DFD28[node->entryNo].unk20 != 0) {
            if ((entry->unk20 & 0x100001) && (eff->flags & 1)) {
                eff->flags &= ~1;
                if (eff->effect[0] != 0xFF) {
                    SEF_FuncDelete(eff->effect[0]);
                    eff->effect[0] = 0xFF;
                }
            }
            if ((entry->unk20 & 0x100004) && (eff->flags & 2)) {
                eff->flags &= ~2;
                if (eff->effect[1] != 0xFF) {
                    SEF_FuncDelete(eff->effect[1]);
                    eff->effect[1] = 0xFF;
                }
                if (eff->flags & 4) {
                    eff->effect[2] = SEF_FuncRgst(0x20, node->unit, node->unit, 0, 0, 0, -1);
                }
            }
            if ((entry->unk20 & 0x100002) && (eff->flags & 4)) {
                eff->flags &= ~4;
                if (eff->effect[2] != 0xFF) {
                    SEF_FuncDelete(eff->effect[2]);
                    eff->effect[2] = 0xFF;
                }
            }
            if ((entry->unk20 & 0x3E00000) && (eff->flags & 8)) {
                eff->flags &= ~8;
            }
            if ((entry->unk20 & 0x800004) && !(eff->flags & 0xA)) {
                func_0053C930(node->unit, D_0059C7F8[18][isTeki], 1, 0xFF);
            }
        }
        if (node->kind == 0x2F || node->kind == 0x5D) {
            SES_SetModelStatusPosition(node->unit);
        } else if (node->kind == 0x2E) {
            if (node->unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (D_005DF058[i].modelID != 0xFFFFFFFF && (!(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2))) {
                        model = B3D_GetModel(D_005DF058[i].modelID);
                        model2 = B3D_GetModel(D_005DEFB8[i]);
                        pos1 = &model->matrix->pos;
                        pos2 = &model2->matrix->pos;
                        pos1->y -= 500.0f;
                        pos2->y -= 500.0f;
                        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                        B3D_MatrixUpdate((B3dMatrix *)model2->matrix);
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    if (D_005DF058[i].modelID != 0xFFFFFFFF) {
                        model = B3D_GetModel(D_005DF058[i].modelID);
                        model2 = B3D_GetModel(D_005DEFB8[i]);
                        pos1 = &model->matrix->pos;
                        pos2 = &model2->matrix->pos;
                        pos1->y -= 500.0f;
                        pos2->y -= 500.0f;
                        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                        B3D_MatrixUpdate((B3dMatrix *)model2->matrix);
                    }
                }
            }
        }
        if ((node->kind == 0x12 || node->kind == 0x28 || node->kind == 0x29
             || (node->kind == 0x1D && (D_005DFD28[node->entryNo - 1].unk4 == 4 || D_005DFD28[node->entryNo - 1].unk4 == 5)))
            && D_005E1C83 == 1) {
            attacker = D_005DFD28[node->entryNo - 1].unit;
            if (node->unit < 6) {
                side = node->unit;
            } else {
                side = node->unit - 6;
            }
            dirA.x = D_005950C0[node->unit].x;
            dirA.y = D_005950C0[node->unit].y;
            dirA.z = 0.0f;
            tmp.x = dirA.x - eff->unk28;
            tmp.y = dirA.y - eff->unk2C;
            tmp.z = dirA.z - eff->unk30;
            RwV3dNormalize(&dirA, &tmp);
            dirB.x = D_00595148[attacker][side].x;
            dirB.y = 0.3f;
            dirB.z = D_00595148[attacker][side].z;
            tmp.x = dirB.x - eff->unk28;
            tmp.y = dirB.y - eff->unk2C;
            tmp.z = dirB.z - eff->unk30;
            RwV3dNormalize(&dirB, &tmp);
            tmp.x = dirA.x * dirB.x;
            tmp.z = dirA.z * dirB.z;
            ang = acosf(tmp.x + tmp.z) / 6.2831855f;
            if ((node->unit < 6 && dirB.x > 0.0f) || (node->unit >= 6 && dirB.x < 0.0f)) {
                ang = 0.0f - ang;
            }
            eff->unk50 = 10.0f;
            eff->unk0 |= 4;
            eff->unk4C = ang / 10.0f;
        }
        if (node->kind >= 0x61 && node->kind <= 0x64) {
            eff->unk0 |= 8;
            eff->unk7 = eff->unk8 = 0x18;
            B3D_ModelSetNodeAlpha(SES_GetModelID(node->unit), -1, 1);
            B3D_ModelSetMaterialAlpha(0xFF, SES_GetModelID(node->unit), -1);
            SEF_WeaponEraseCustomMS(node->unit, 0);
            model = B3D_GetModel(D_005DEFB8[node->unit]);
            model->unkE = (u16)model->unkE & 0xFFFE;
            func_0053EB28(node->unit, 2);
            if (eff->flags & 1) {
                eff->flags &= ~1;
                if (eff->effect[0] != 0xFF) {
                    SEF_FuncDelete(eff->effect[0]);
                    eff->effect[0] = 0xFF;
                }
            }
            if (eff->flags & 2) {
                eff->flags &= ~2;
                if (eff->effect[1] != 0xFF) {
                    SEF_FuncDelete(eff->effect[1]);
                    eff->effect[1] = 0xFF;
                }
            }
            if (eff->flags & 4) {
                eff->flags &= ~4;
                if (eff->effect[2] != 0xFF) {
                    SEF_FuncDelete(eff->effect[2]);
                    eff->effect[2] = 0xFF;
                }
            }
        }
        if (node->unit < 6 && (node->kind >= 0x4A && node->kind <= 0x4B)) {
            func_0053EB28(node->unit, 1);
        }
        if (node->unit >= 6 && node->kind == 0x4A && func_0053D8D8(node->unit) == 2) {
            eff->unk0 |= 0x10;
            eff->unk7 = eff->unk8 = 0x1E;
            B3D_ModelSetNodeAlpha(SES_GetModelID(node->unit), -1, 1);
            B3D_ModelSetMaterialAlpha(0, SES_GetModelID(node->unit), -1);
            model = B3D_GetModel(SES_GetModelID(node->unit));
            model->unkE |= 1;
        }
        if (node->kind >= 0x4D && node->kind <= 0x52) {
            func_00536938(3, 0, 0, 0);
            if (node->kind == 0x4E || node->kind == 0x52) {
                SEC_StartCameraVibration(10);
            }
        }
        node->unk1 = 1;
    case 1:
        done = 1;
        if (!(eff->unk54 & 4)) {
            done = 0;
            switch (cmd->type) {
            case 2:
                eff->unk5C -= sesPlaySpeed;
                if (eff->unk60 > 0 && eff->unk60 != 0xFF && eff->unk60 != 0xFE) {
                    eff->unk60 = eff->unk60 - sesPlaySpeed;
                }
                if (eff->unk54 & 2) {
                    if (eff->unk60 <= 0) {
                        if (D_005E0EB8[2].id == 0xF6 && D_005E0EB8[2].owner == node->unit) {
                            sndAddr = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[2].id))));
                            if (SNDDRV_RegistSndData_USR(D_005E0EB8[2].id, (u32)sndAddr, 0) == 0) {
                                SNDDRV_StartSound(D_005E0EB8[2].id);
                            }
                        } else if (D_005E0EB8[3].id == 0xF6 && D_005E0EB8[3].owner == node->unit) {
                            sndAddr = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[3].id))));
                            if (SNDDRV_RegistSndData_USR(D_005E0EB8[3].id, (u32)sndAddr, 0) == 0) {
                                SNDDRV_StartSound(D_005E0EB8[3].id);
                            }
                        }
                        eff->unk60 = 0xFE;
                    } else if (eff->unk60 == 0xFE && !(eff->unk54 & 8)) {
                        if (D_005E0EB8[2].id == 0xF6 && D_005E0EB8[2].owner == node->unit) {
                            if (SNDDRV_GetStat(D_005E0EB8[2].id) == 4 || SNDDRV_GetStat(D_005E0EB8[2].id) == 0) {
                                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[2].id))));
                                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[2].id))));
                                D_005E0EB8[2].id = -1;
                                eff->unk60 = 0xFF;
                            }
                        } else if (D_005E0EB8[3].id == 0xF6 && D_005E0EB8[3].owner == node->unit) {
                            if (SNDDRV_GetStat(D_005E0EB8[3].id) == 4 || SNDDRV_GetStat(D_005E0EB8[3].id) == 0) {
                                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[3].id))));
                                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[3].id))));
                                D_005E0EB8[3].id = -1;
                                eff->unk60 = 0xFF;
                            }
                        } else {
                            eff->unk60 = 0xFF;
                        }
                    }
                    if (eff->unk5C <= 0.0f && SEC_JikkoIsEndCamera() == 1 && eff->unk60 == 0xFF) {
                        done = 1;
                    }
                } else if (eff->unk0 & 0x80) {
                    if (eff->unk5C <= 0.0f) {
                        D_005E1C78[node->unit] = 3;
                        if (node->unit >= 6) {
                            if (func_0053D8D8(node->unit) == 0) {
                                func_0053EB28(node->unit, 0);
                            }
                        }
                        if (node->unit >= 6 && func_0053D8D8(node->unit) != 2) {
                            func_0053C930(node->unit, 3, 1, 0xFF);
                            eff->unk60 = 0xFF;
                            eff->unk5C = 30.0f;
                            if (GLB_DATA->unk12F60[node->unit - 6].unk0 != 0xAC && GLB_DATA->unk12F60[node->unit - 6].unk0 != 0xAE) {
                                func_0053E708(node->unit, node->target, 0xB, 0xF);
                            }
                        } else {
                            func_0053C930(node->unit, 7, 1, 0xFF);
                            tms = &SES_TEKI_MS(node->unit);
                            msKind = D_005960F0[tms->unk3A[0] - 0x10C];
                            eff->unk60 = D_00596148[msKind];
                            eff->unk5C = D_005962F8[msKind][D_00595BB0[7][0].unk2].unk0 + 15.0f;
                            if (eff->unk5C < 100.0f) {
                                func_0053E708(node->unit, node->target, 0xB, eff->unk5C);
                            } else {
                                func_0053E708(node->unit, node->target, 0xB, 100);
                            }
                        }
                        eff->unk54 |= 2;
                    }
                } else {
                    if (eff->unk5C < 6.0f && !(eff->unk54 & 1)) {
                        func_0053E4B0(node->unit, node->target, 0xB, 0, 1);
                        func_00536820(0x11F, 1);
                        eff->unk54 |= 1;
                        func_00536938(3, 0, 0, 0);
                    }
                    eff->unk60++;
                    if (node->unit < 6 && eff->unk60 == 0x29) {
                        SEF_FuncRgst(1, node->unit, node->target, 0, 0, 0, 1);
                    }
                    if (eff->unk5C <= 0.0f) {
                        if (!(D_005E1C78[node->unit] & 1)) {
                            if (node->unit < 6) {
                                func_0053EB28(node->unit, 0);
                            } else {
                                model = B3D_GetModel(D_005DF058[node->unit].modelID);
                                model->unkE = (u16)model->unkE & 0xFFFE;
                                SEF_WeaponEraseCustomMS(node->unit, 0);
                                model = B3D_GetModel(D_005DEFB8[node->unit]);
                                model->unkE = (u16)model->unkE & 0xFFFE;
                                func_0053EB28(node->unit, 2);
                                func_0053C930(node->unit, 0, 1, 0xFF);
                            }
                            D_005E1C78[node->unit] = 1;
                            if (eff->effect[0] != 0xFF) {
                                eff->flags &= ~1;
                                SEF_FuncDelete(eff->effect[0]);
                                eff->effect[0] = 0xFF;
                            }
                            if (eff->effect[1] != 0xFF) {
                                eff->flags &= ~2;
                                SEF_FuncDelete(eff->effect[1]);
                                eff->effect[1] = 0xFF;
                            }
                            if (eff->flags & 4) {
                                eff->flags &= ~4;
                                if (eff->effect[2] != 0xFF) {
                                    SEF_FuncDelete(eff->effect[2]);
                                    eff->effect[2] = 0xFF;
                                }
                            }
                            if (eff->flags & 8) {
                                eff->flags &= ~8;
                            }
                            bit = 1;
                            nChara = 0;
                            count = 0;
                            for (n = 0; n < 32; n++, bit <<= 1) {
                                if (entry->unk24 & bit) {
                                    if (n < 21) {
                                        msList[count++] = D_005960A0[n];
                                    } else {
                                        charaList[nChara++] = D_005960A0[n];
                                    }
                                }
                            }
                            charaList[nChara] = -1;
                            msList[count] = -1;
                            if (node->unit < 6) {
                                SNTZENEIW_SetMSStatus(node->unit, msList);
                                SNTSTW_SetMSStatus(node->unit, msList);
                                SNTZENEIW_SetCharaStatus(node->unit, charaList);
                            } else {
                                SNTANALYSEW_SetMSStatus(node->unit, msList);
                                SNTANALYSEW_SetCharaStatus(node->unit, charaList);
                            }
                        }
                        eff->unk54 |= 2;
                        eff->unk5C = 30.0f;
                    }
                }
                break;
            case 3:
                eff->unk5C -= sesPlaySpeed;
                if (eff->unk5C <= 30.0f) {
                    if (eff->unk5C == 30.0f) {
                        if (entry->unkC != 25000) {
                            motion = 8;
                            if (D_005E0CE0[node->unit] == 1) {
                                motion = 2;
                            } else if (D_005E0CE0[node->unit] == 2) {
                                motion = 5;
                            }
                            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                                isTeki = 0;
                            } else {
                                isTeki = 1;
                            }
                            func_0053C930(node->unit, D_0059C7F8[motion][isTeki], 1, 0xFF);
                            func_00536820(0x119, 1);
                            if (entry->unkC != 20000) {
                                if (entry->unk1C != 0) {
                                    if (entry->unk1C & 0x6000) {
                                        type = 8;
                                    } else if (entry->unk1C & 0x18000) {
                                        type = 9;
                                    } else if (entry->unk1C & 0x60000) {
                                        type = 0xA;
                                    }
                                } else {
                                    type = 4;
                                }
                                SEF_DamageNumDisp(node->unit, type, 0, 1, 0);
                            }
                        } else {
                            scale[0] = scale[1] = scale[2] = 1.0f;
                            color[0] = color[1] = color[2] = color[3] = 0xFF;
                            if (node->unit >= 6) {
                                scale[0] = scale[1] = scale[2] = SES_TEKI_MS(node->unit).unk20 / 10.0f;
                            }
                            SEF_FuncRgst2(0x38, node->unit, node->target, 0, scale, color, 0, 0, 1);
                            func_00536820(0x13D, 1);
                            SEF_DamageNumDisp(node->unit, 1, 0, delay, 0);
                        }
                        if ((node->kind == 0x2E || node->kind == 0x3A) && D_005E1C86 != 0 && D_005E1C87 != 0
                            && D_005E1C86 == D_005E1C87) {
                            args[0] = 0;
                            INFOW_Open(0x6C, args);
                            D_005E1C88 = 1;
                        }
                    }
                    if (eff->unk5C <= 0.0f) {
                        done = 1;
                    }
                }
                break;
            case 4:
                eff->unk5C -= sesPlaySpeed;
                eff->unk60++;
                if (eff->unk60 == 6) {
                    motion = 8;
                    if (D_005E0CE0[node->unit] == 1) {
                        motion = 2;
                    } else if (D_005E0CE0[node->unit] == 2) {
                        motion = 5;
                    }
                    if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                        isTeki = 0;
                    } else {
                        isTeki = 1;
                    }
                    func_0053C930(node->unit, D_0059C7F8[motion][isTeki], 1, 0xFF);
                }
                if (eff->unk5C <= 0.0f) {
                    done = 1;
                }
                break;
            case 5:
                if (eff->unk5C > 0.0f) {
                    eff->unk5C -= sesPlaySpeed;
                    if (eff->unk5C <= 0.0f) {
                        SNTANALYSE_Start(node->unit);
                        INFOW_Open(0x24, NULL);
                    }
                } else if (SNTANALYSEW_IsEnd() == 1) {
                    INFOW_Close();
                    done = 1;
                }
                break;
            case 0:
                done = 1;
                break;
            case 1:
            case 6:
            case 8:
                eff->unk5C -= sesPlaySpeed;
                if (eff->unk5C <= 0.0f) {
                    done = 1;
                }
                break;
            case 7:
                done = func_0053D788(node->unit, 0, 1, 0xFF) == 2;
                break;
            }
        }
        if (done != 1) {
            return;
        }
        eff->unk54 |= 4;
        if (((cmd->flags & 0x40) && D_00595E00[(u16)node->unk6] >= 1000)
            || ((cmd->flags & 0x80) && D_00596050[(u16)node->unk6 - 0x354] >= 1000)) {
            if (cmd->flags & 0x40) {
                se = D_00595E00[(u16)node->unk6] - 1000;
            } else {
                se = D_00596050[(u16)node->unk6 - 0x354] - 1000;
            }
            if (!(eff->unk54 & 8)) {
                if (D_005E0EB8[0].id == se && D_005E0EB8[0].owner == node->unit) {
                    if (SNDDRV_GetStat(D_005E0EB8[0].id) == 4 || SNDDRV_GetStat(D_005E0EB8[0].id) == 0) {
                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
                        D_005E0EB8[0].id = -1;
                        eff->unk54 |= 8;
                    }
                } else if (D_005E0EB8[1].id == se && D_005E0EB8[1].owner == node->unit) {
                    if (SNDDRV_GetStat(D_005E0EB8[1].id) == 4 || SNDDRV_GetStat(D_005E0EB8[1].id) == 0) {
                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
                        D_005E0EB8[1].id = -1;
                        eff->unk54 |= 8;
                    }
                } else {
                    eff->unk54 |= 8;
                }
            }
        } else {
            eff->unk54 |= 8;
        }
        if ((eff->unk54 & 0xC) != 0xC) {
            return;
        }
        if (cmd->type != 2) {
            if (cmd->type != 8 && cmd->type != 5 && (node->kind == 0x46 || node->kind == 0xC)) {
                if (node->unit < 6) {
                    i = 0;
                    do {
                        if (SES_MIKATA_MS(node->unit).unk22[i].type == 0) {
                            SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[SES_MIKATA_MS(node->unit).unk22[i].part].unk20, 1, 0, 0);
                            break;
                        }
                        i++;
                    } while (i < 6);
                } else {
                    for (i = 0; i < 6; i++) {
                        if (func_0053D8D8(node->unit) != 2) {
                            if (SES_TEKI_MS(node->unit).unk22[i].type == 0) {
                                SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[SES_TEKI_MS(node->unit).unk22[i].part].unk20, 1, 0, 0);
                                break;
                            }
                        }
                    }
                }
            }
            if (node->kind != 0x6E && entry->unk1C != 0) {
                if (entry->unk1C & 1) {
                    eff->effect[0] = SEF_FuncRgst(0x1E, node->unit, node->target, 0, 0, 0, -1);
                    eff->flags |= 1;
                }
                if (entry->unk1C & 4) {
                    eff->effect[1] = SEF_FuncRgst(0x1F, node->unit, node->target, 0, 0, 0, -1);
                    eff->flags |= 2;
                    D_005E0CE0[node->unit] = 0;
                    if (eff->effect[2] != 0xFF) {
                        SEF_FuncDelete(eff->effect[2]);
                        eff->effect[2] = 0xFF;
                    }
                }
                if (entry->unk1C & 2) {
                    eff->flags |= 4;
                    if (!(eff->flags & 2) && eff->effect[1] == 0xFF) {
                        eff->effect[2] = SEF_FuncRgst(0x20, node->unit, node->target, 0, 0, 0, -1);
                    }
                }
                if (entry->unk1C & 0x800000) {
                    eff->flags |= 8;
                    D_005E0CE0[node->unit] = 0;
                }
            }
            if (node->kind != 9 && node->kind != 0x5B && node->kind != 0x1C) {
                if (D_005E0CE0[node->unit] == 1 || D_005E0CE0[node->unit] == 2) {
                    mode = 0;
                } else {
                    mode = 1;
                }
                if (D_005E1C78[node->unit] & 1) {
                    mode = 2;
                }
                if (mode == 1) {
                    if (node->kind == 1 && !(eff->flags & 0xA) && eff->unkC == 7) {
                        if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                            func_0053C930(node->unit, 8, 1, 0xFF);
                        } else {
                            func_0053C930(node->unit, 0, 1, 0xFF);
                        }
                    } else {
                        func_0053C930(node->unit, 0, 1, 0xFF);
                    }
                } else if ((node->kind >= 0x27 && node->kind <= 0x28) || node->kind == 0x6E) {
                    if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                        isTeki = 0;
                    } else {
                        isTeki = 1;
                    }
                    motion = 4;
                    if (D_005E0CE0[node->unit] == 1) {
                        motion = 1;
                    }
                    func_0053C930(node->unit, D_0059C7F8[motion][isTeki], 1, 0xFF);
                } else if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                    if (D_005E0CE0[node->unit] == 1) {
                        func_0053D708(node->unit, 9);
                    } else {
                        func_0053D708(node->unit, 0xC);
                    }
                } else {
                    func_0053D708(node->unit, 2);
                }
            }
            if (node->kind == 9) {
                D_005E0CE0[node->unit] = 1;
            } else if (node->kind == 0x5B) {
                D_005E0CE0[node->unit] = 2;
            }
        }
        if (cmd->msg != 0xFFFF
            || ((node->kind == 0x20 || node->kind == 0x32 || node->kind == 0x21 || node->kind == 0x34 || node->kind == 0x30 || node->kind == 0x3C
                 || node->kind == 0x2E || node->kind == 0x3A || node->kind == 0x23 || node->kind == 0x38 || node->kind == 0x26 || node->kind == 0x40)
                && D_005E1C88 == 1)
            || (node->kind >= 0x27 && node->kind <= 0x29) || node->kind == 0x66 || node->kind == 0x68 || node->kind == 0x6A) {
            INFOW_Close();
        }
        if (((node->kind >= 0x4D && node->kind <= 0x4E) || node->kind == 0x52) && D_005DFD28[node->entryNo + 1].unk4 == 0x2D
            && func_00553460(node->target, 0) == 1) {
            for (slot = 0; slot < 6; slot++) {
                ent = &D_005DF058[slot];
                unitEff = &D_005DE7D8[slot];
                B3D_GetModel(SES_GetModelID(slot));
                if (ent->modelID == 0xFFFFFFFF) {
                    continue;
                }
                model = B3D_GetModel(ent->modelID);
                shadow = B3D_GetModel(D_005DEFB8[slot]);
                model->unkE |= 1;
                shadow->unkE |= 1;
                i = 0;
                do {
                    if (SES_MIKATA_MS(slot).unk22[i].type == 0) {
                        SEF_WeaponDispChange(slot, GLB_DATA->unk22FC[SES_MIKATA_MS(slot).unk22[i].part].unk20, 1, 0, 1);
                        break;
                    }
                    i++;
                } while (i < 6);
                if (D_005E1C78[slot] & 1) {
                    func_0053EB28(slot, 0);
                } else {
                    func_0053EB28(slot, 1);
                }
                if (unitEff->flags & 1) {
                    unitEff->flags |= 0x80;
                }
                if (unitEff->flags & 2) {
                    unitEff->flags |= 0x80;
                }
                if ((unitEff->flags & 4) && !(unitEff->flags & 2)) {
                    unitEff->flags |= 0x80;
                }
                pos = &model->matrix->pos;
                pos->x = D_005950C0[slot].x;
                pos->y = D_005950C0[slot].y;
                pos->z = D_005950C0[slot].z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                unitEff->unk28 = D_005950C0[slot].x;
                unitEff->unk2C = D_005950C0[slot].y;
                unitEff->unk30 = D_005950C0[slot].z;
                if (unitEff->unkA != 0xFF) {
                    SES_ClearModelCallback(slot, unitEff->unkA);
                }
                unitEff->unk9 = slot;
                unitEff->unkA = SES_SetModelCallback(slot, (SesModelCallback)func_0053EE98);
                model = B3D_GetModel(D_005DEFB8[slot]);
                mat = model->matrix;
                pos = &mat->pos;
                SES_GetModelPosition(slot, &tmp);
                pos->x = tmp.x;
                pos->y = tmp.y;
                pos->z = tmp.z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            }
            for (slot = 6; slot < 11; slot++) {
                if (!(D_005E1C78[slot] & 1) || (D_005E1C78[slot] & 2)) {
                    ent = &D_005DF058[slot];
                    unitEff = &D_005DE7D8[slot]; /* set again below, as in the first loop's layout */
                    model = B3D_GetModel(ent->modelID);
                    model->unkE |= 1;
                    shadow = B3D_GetModel(D_005DEFB8[slot]);
                    shadow->unkE |= 1;
                    if (func_0053D8D8(slot) != 2) {
                        i = 0;
                        do {
                            if (SES_TEKI_MS(slot).unk22[i].type == 0) {
                                SEF_WeaponDispChange(slot, GLB_DATA->unk22FC[SES_TEKI_MS(slot).unk22[i].part].unk20, 1, 0, 1);
                                break;
                            }
                            i++;
                        } while (i < 6);
                    }
                    if (!(D_005E1C78[slot] & 1) || func_0053D8D8(slot) != 0) {
                        func_0053EB28(slot, 1);
                    } else if ((D_005E1C78[slot] & 2) && func_0053D8D8(slot) == 0) {
                        func_0053EB28(slot, 0);
                    }
                    unitEff = &D_005DE7D8[slot];
                    if (unitEff->flags & 1) {
                        unitEff->flags |= 0x80;
                    }
                    if (unitEff->flags & 2) {
                        unitEff->flags |= 0x80;
                    }
                    if ((unitEff->flags & 4) && !(unitEff->flags & 2)) {
                        unitEff->flags |= 0x80;
                    }
                    pos = &model->matrix->pos;
                    pos->x = D_005950C0[slot].x;
                    pos->y = D_005950C0[slot].y;
                    pos->z = D_005950C0[slot].z;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                    unitEff->unk28 = D_005950C0[slot].x;
                    unitEff->unk2C = D_005950C0[slot].y;
                    unitEff->unk30 = D_005950C0[slot].z;
                    if (unitEff->unkA != 0xFF) {
                        SES_ClearModelCallback(slot, unitEff->unkA);
                    }
                    unitEff->unk9 = slot;
                    unitEff->unkA = SES_SetModelCallback(slot, (SesModelCallback)func_0053EE98);
                    model = B3D_GetModel(D_005DEFB8[slot]);
                    mat = model->matrix;
                    pos = &mat->pos;
                    SES_GetModelPosition(slot, &tmp);
                    pos->x = tmp.x;
                    pos->y = tmp.y;
                    pos->z = tmp.z;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                }
            }
        }
        D_005E1120[no] = D_005E111A;
        D_005E111A = no;
        if (D_005E1119 == no) {
            if (node->next != 0xFF) {
                D_005E1119 = node->next;
            } else {
                D_005E1119 = 0xFF;
            }
        } else {
            p = &D_005E1188[D_005E1119];
            for (;;) {
                if (p->next == no) {
                    p->next = node->next;
                    break;
                }
                p = &D_005E1188[p->next];
            }
        }
        D_005E1118--;
        break;
    }
}
