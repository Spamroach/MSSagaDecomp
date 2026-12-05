#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef void (*SesModelCallback)(void);
typedef void (*SesActionFunc)(u8 no);
/* Work of the action performance player (D_005E0D28): unit moves and light fades. */
typedef struct SesLightWork { u8 flags; u8 damageNo; u8 hold[11]; u8 moveUnit[11]; f32 moveFrame[11]; B3dV3d moveStep[11]; B3dRGBA modelLight; f32 modelCol[4]; f32 modelStep[4]; f32 modelFrame; B3dRGBA bgTarget; f32 bgColor[4]; f32 bgStep[4]; f32 bgFrames; u8 bgEffect; u8 pad119[3]; } SesLightWork;
typedef struct SesDamageKind { u8 flag; u8 pad1; u16 kind[6]; } SesDamageKind;
extern SesActionNode D_005E1188[100];
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern s32 D_005DEFB8[11];
extern SesEnshutsuEntry D_005DFD28[];
extern SentoActResult actionResult[];
extern u8 D_005E1C78[];
extern B3dV3d D_005950C0[11];
extern u8 D_00595DC0[];
extern s16 D_00595E90[];
extern s16 D_00595F70[];
extern SesDamageKind D_0059C6E2[];
extern u8 *D_005E0E9C;
extern f32 D_005E0EA0;
extern f32 D_005E0EA4;
extern u8 D_005E0EA8[11];
extern SesSeSlot D_005E0EB8[4];
extern u8 D_005E1118;
extern u8 D_005E1119;
extern u8 D_005E111A;
extern u8 D_005E1120[100];
extern f32 sesPlaySpeed;
extern B3dRGBA SEB_GetModelLightColor(void);
extern B3dRGBA SEB_GetBgLightColor(void);
extern void SEB_SetModelLightColor(u8 r, u8 g, u8 b, u8 a);
extern void SEB_SetBgLightColor(u8 r, u8 g, u8 b, u8 a);
extern void SEC_SetCameraAnimSpeed(f32 speed);
extern void SEC_SetStatusCameraFlag(s32 flag);
extern void SEC_StartEnshutsuCamera(u16 camNo, u16 unit, u16 target, s16 tech, s32 flag);
extern void SEF_DamageNumDisp(u8 unit, u16 kind, s16 value, u8 delay, u8 line);
extern void SEF_FuncDelete(u8 no);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
extern s32 SEF_FuncRgst2(u16 kind, u8 unit, u8 target, u16 arg3, f32 *scale, u8 *color, u16 pattern, u16 delay, s16 arg8);
extern void SEF_WeaponDispChange(u8 unit, u16 weapon, s32 arg2, s32 arg3, s32 arg4);
extern void SEF_WeaponDispCustomMS(u8 unit, u16 weapon, u8 disp, u8 type, u8 mode);
extern void SEF_WeaponEraseCustomMS(u8 unit, u8 type);
extern void SES_ClearModelCallback(u8 slot, u8 index);
extern s32 SES_GetModelID(u8 slot);
extern void SES_GetModelPosition(u8 slot, B3dV3d *out);
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern u8 SES_SetModelCallback(u8 slot, SesModelCallback callback);
extern s32 SK_ChargeTypeCheck(u16 skill, u16 weapon, u8 kind);
extern void SNTANALYSEW_SetCharaStatus(u8 no, s8 *list);
extern void SNTANALYSEW_SetEnemyHP(u8 no, s32 hp);
extern void SNTANALYSEW_SetMSStatus(u8 no, s8 *list);
extern void SNTSTW_SetMSStatus(u8 no, s8 *list);
extern void SNTZENEIW_ChangeCharge(s32 id, s16 charge);
extern void SNTZENEIW_ChangeHP(s32 id, s16 hp);
extern void SNTZENEIW_SetCharaStatus(s32 no, s8 *list);
extern void SNTZENEIW_SetMSStatus(s32 no, s8 *list);
extern s32 SentoNaibu_ChargeHangekiChk(u16 charNo);
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *bukiList, u16 *posList);
extern void func_00536820(u16 id, u16 value);
extern void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3);
extern void func_0053D448(u8 unit, u8 step, u8 flags, u8 arg3, u8 arg4);
extern void func_0053D708(u8 unit, u8 motion);
extern s32 func_0053D788(u8 unit, u8 hold, u8 arg2, u8 arg3);
extern void func_0053D890(u8 unit, u8 on);
extern s32 func_0053D8D8(u8 id);
extern s32 func_0053D988(u16 tech);
extern u16 func_0053D9F8(u8 unit, u16 tech, u16 sub);
extern void func_0053DC70(u8 flags, u8 unit, u16 tech, u8 repeat, u8 delay, u8 interval);
extern void func_0053E4B0(u8 unit, u8 target, u8 kind, u8 delay, u8 arg4);
extern void func_0053EA20(u8 unit, u8 target, u8 kind, u8 delay, u8 waves);
extern void func_0053EB28(u8 slot, u8 mode);
extern void func_0053EE98(s32 modelID);
extern void func_00553040(u8 unit, u8 kind, u8 arg2);
extern s32 func_00553460(u8 unit, u8 kind);
/* code */
/* Mobile suit data of a player unit (0..5) and of an enemy unit (6..10). */
#define SES_PLAYER_MS(u) (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[u]].unk0])
#define SES_ENEMY_MS(u) (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[(u) - 6].unk0].unk2])
#define SES_WEAPON_NO(item) (GLB_DATA->unk22FC[item].unk20)
/* Deletes the status effects (poison, ...) that are shown on a unit. */
#define SES_DELETE_UNIT_EFFECTS(eff)                     \
    if ((eff)->flags & 1) {                              \
        if ((eff)->effect[0] != 0xFF) {                  \
            SEF_FuncDelete((eff)->effect[0]);            \
            (eff)->effect[0] = 0xFF;                     \
        }                                                \
    }                                                    \
    if ((eff)->flags & 2) {                              \
        if ((eff)->effect[1] != 0xFF) {                  \
            SEF_FuncDelete((eff)->effect[1]);            \
            (eff)->effect[1] = 0xFF;                     \
        }                                                \
    }                                                    \
    if ((eff)->flags & 4) {                              \
        if ((eff)->effect[2] != 0xFF) {                  \
            SEF_FuncDelete((eff)->effect[2]);            \
            (eff)->effect[2] = 0xFF;                     \
        }                                                \
    }
/* Registers the status effects again on a unit that is shown again. */
#define SES_RGST_UNIT_EFFECTS(eff, u)                                        \
    if ((eff)->flags & 1) {                                                  \
        (eff)->effect[0] = SEF_FuncRgst(0x1E, (u), (u), 0, 0, 0, -1);        \
    }                                                                        \
    if ((eff)->flags & 2) {                                                  \
        (eff)->effect[1] = SEF_FuncRgst(0x1F, (u), (u), 0, 0, 0, -1);        \
    }                                                                        \
    if (!((eff)->flags & 2) && ((eff)->flags & 4)) {                         \
        (eff)->effect[2] = SEF_FuncRgst(0x20, (u), (u), 0, 0, 0, -1);        \
    }
/* Sets `out` to the number kind (SEF_DamageNumDisp) of one bit of the status mask of a damage result,
 * 0 for a bit that has no number. */
#define SES_STATUS_KIND(out, mask)                      \
    if ((mask) & 1) (out) = 0xB;                        \
    else if ((mask) & 2) (out) = 0xC;                   \
    else if ((mask) & 4) (out) = 0xD;                   \
    else if ((mask) & 0x180) (out) = 5;                 \
    else if ((mask) & 0x600) (out) = 6;                 \
    else if ((mask) & 0x1800) (out) = 7;                \
    else if ((mask) & 0x6000) (out) = 8;                \
    else if ((mask) & 0x18000) (out) = 9;               \
    else if ((mask) & 0x60000) (out) = 0xA;             \
    else if ((mask) & 0x200000) (out) = 0xE;            \
    else if ((mask) & 0x400000) (out) = 0x10;           \
    else if ((mask) & 0x800000) (out) = 0xF;            \
    else if ((mask) & 0x3000000) (out) = 0x11;          \
    else (out) = 0

/* Attack performance action: plays the performance script of action node `no` (unit placement,
 * motions, effects, cameras, sounds, light fades, damage numbers and status changes, unit moves) until it
 * waits, then advances the unit moves, the light fades and the motions; at the script's end it unlinks its
 * action node. Sibling of func_0054FAC0 (technique performance).
 * What the original compiled from, where it is not the obvious spelling (each one changes the code):
 * - the floor position number goes through `posNo` before it is stored (case 0), and the number kind of
 *   SEF_DamageNumDisp is one variable (`numKind`) for the damage and the status numbers (case 15);
 * - case 1's enemy loop sets `eff` at the top of the loop and again before the effect flags;
 * - case 1 (`motion = 6; else motion = 0;`) and case 2 (`prm2 = motion = 6;`, and the unused read of the
 *   target's enemy record) keep assignments whose values are never used;
 * - `if (prm1 == 2) u = list[i]; else u = i;` (not `u = i; if ...`), `target < 6` / `unit < 6` spelled out at
 *   every use, and the result tables read as res->unk3C[u] / res->unk828[u][0] / res->hp[u][0]. */
void func_005480F8(u8 no)
{
    s8 msList[16];
    s8 charaList[16];
    u8 order[11];
    u8 zenei[6];
    u8 teki[5];
    s16 bukiList[6];
    s16 posList[6];
    B3dV3d move;
    f32 scale[3];
    B3dV3d pos;
    B3dRGBA color;
    GlbRec1DA8 *pms;
    s32 done;
    u8 unit;
    u8 target;
    u8 kind;
    u8 delay;
    s32 useScale;
    u8 prm1;
    s32 total;
    s32 count;
    GlbRec12024 *waza;
    SentoActResult *res;
    SesActionNode *node;
    SesUnitEffect *eff;
    B3dModel *body;
    B3dModel *shadow;
    GlbRec1BAE8 *ems;
    u8 seKind;
    s16 se;
    s32 side;
    u8 prm2;
    u8 prm3;
    u8 prm4;
    u8 prm5;
    u8 prm6;
    u8 i;
    s32 msgArg;
    u8 u;
    u8 a;
    u8 b;
    B3dV3d *vp;
    u8 *state;
    u8 holdOn;
    s32 *dmg;
    s32 *unitDmg;
    SesDamageKind *dk;
    B3dV3d *mp;
    s32 num;
    SesModelEntry *entry;
    u8 n;
    u8 nz;
    u8 nt;
    u8 line;
    SesLightWork *w;
    u8 motion;
    u8 k;
    u16 numKind; /* kind argument of SEF_DamageNumDisp */
    u16 wno;
    u16 tech;
    s32 j;
    GlbRecBFA8 *weapon;
    u8 cnt;
    s32 mask;
    u8 bitNo;
    f32 speed;
    u8 posNo;    /* floor position number of a unit (index of D_005950C0) */

    w = &D_005E0D28;
    node = &D_005E1188[no];
    kind = node->unk6;
    unit = node->unit;
    target = node->target;
    waza = &GLB_DATA->unk12024[kind];
    res = actionResult;
    done = 0;
    D_005E0EA0 += sesPlaySpeed;
    for (j = 0; j < 8; j++, res++) {
        if (res->chara[0] == unit) {
            break;
        }
    }
    if (D_005E0EA4 > 0.0f) {
        D_005E0EA4 -= sesPlaySpeed;
    }
    if (unit >= 6 && kind >= 0x31) {
        useScale = D_00595DC0[kind - 0x31] < 0x1C;
    } else {
        useScale = 1;
    }

    while (D_005E0EA4 <= 0.0f && done == 0) {
        /* Random order of the living units, split into the player and the enemy side. */
        cnt = 0;
        for (i = 0; i < 11; i++) {
            order[i] = 0xFF;
            if (!(D_005E1C78[i] & 1)) {
                order[cnt++] = i;
            }
        }
        for (cnt = 0; cnt < 20;) {
            a = ((RND_Godo0() >> 8) * 11) >> 24;
            b = ((RND_Godo0() >> 8) * 11) >> 24;
            if (a != b) {
                u8 tmp = order[a];
                cnt++;
                order[a] = order[b];
                order[b] = tmp;
            }
        }
        nt = 0;
        nz = 0;
        for (i = 0; i < 11; i++) {
            u = order[i];
            if (u != 0xFF) {
                if (u < 6) {
                    zenei[nz++] = u;
                } else {
                    teki[nt++] = u;
                }
            }
        }
        while (nz < 6) {
            zenei[nz] = 0xFF;
            nz++;
        }
        while (nt < 5) {
            teki[nt] = 0xFF;
            nt++;
        }

        switch (*D_005E0E9C) {
        case 0: /* start: place the units, save the lights */
            w->flags = 0;
            if (waza->unk1A < 0xC && !(kind >= 0x23 && kind <= 0x24) && kind != 0x27) {
                if (unit < 6) {
                    for (i = 0; i < 6; i++) {
                        entry = &D_005DF058[i];
                        eff = &D_005DE7D8[i];
                        if (entry->modelID != 0xFFFFFFFF) {
                            body = B3D_GetModel(entry->modelID);
                            shadow = B3D_GetModel(D_005DEFB8[i]);
                            if (i == unit) {
                                vp = &body->matrix->pos;
                                vp->x = D_005950C0[1].x;
                                vp->y = D_005950C0[1].y;
                                vp->z = D_005950C0[1].z;
                                B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                                vp = &shadow->matrix->pos;
                                vp->x = D_005950C0[1].x;
                                vp->y = D_005950C0[1].y;
                                vp->z = D_005950C0[1].z;
                                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                                if (kind == 0x15) {
                                    if (func_0053D988(res->unk10) == 1) {
                                        SEF_WeaponDispChange(i, SES_WEAPON_NO(res->unk10 & 0x7FFF), 1, 1, 1);
                                        w->flags |= 1;
                                    } else {
                                        SEF_WeaponEraseCustomMS(i, 0);
                                        w->flags |= 2;
                                    }
                                }
                                if (eff->unkA != 0xFF) {
                                    SES_ClearModelCallback(i, eff->unkA);
                                }
                                posNo = 1;
                                eff->unk9 = posNo;
                                eff->unkA = SES_SetModelCallback(i, (SesModelCallback)func_0053EE98);
                            } else {
                                body->unkE = (u16)body->unkE & 0xFFFE;
                                shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                                SEF_WeaponEraseCustomMS(i, 0);
                                func_0053EB28(i, 2);
                                SES_DELETE_UNIT_EFFECTS(eff);
                            }
                        }
                    }
                    if (waza->unk1B == 0) {
                        for (i = 6; i < 11; i++) {
                            entry = &D_005DF058[i];
                            eff = &D_005DE7D8[i];
                            if (!(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                                body = B3D_GetModel(entry->modelID);
                                shadow = B3D_GetModel(D_005DEFB8[i]);
                                if (i == target) {
                                    vp = &body->matrix->pos;
                                    vp->x = D_005950C0[8].x;
                                    vp->y = D_005950C0[8].y;
                                    vp->z = D_005950C0[8].z;
                                    B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                                    vp = &shadow->matrix->pos;
                                    vp->x = D_005950C0[8].x;
                                    vp->y = D_005950C0[8].y;
                                    vp->z = D_005950C0[8].z;
                                    B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                                    if (eff->unkA != 0xFF) {
                                        SES_ClearModelCallback(i, eff->unkA);
                                    }
                                    posNo = 8;
                                    eff->unk9 = posNo;
                                    eff->unkA = SES_SetModelCallback(i, (SesModelCallback)func_0053EE98);
                                } else {
                                    body->unkE = (u16)body->unkE & 0xFFFE;
                                    shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                                    SEF_WeaponEraseCustomMS(i, 0);
                                    func_0053EB28(i, 2);
                                    SES_DELETE_UNIT_EFFECTS(eff);
                                }
                            }
                        }
                    }
                } else {
                    for (i = 6; i < 11; i++) {
                        entry = &D_005DF058[i];
                        eff = &D_005DE7D8[i];
                        if (!(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                            body = B3D_GetModel(entry->modelID);
                            shadow = B3D_GetModel(D_005DEFB8[i]);
                            if (i == unit) {
                                vp = &body->matrix->pos;
                                vp->x = D_005950C0[8].x;
                                vp->y = D_005950C0[8].y;
                                vp->z = D_005950C0[8].z;
                                B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                                vp = &shadow->matrix->pos;
                                vp->x = D_005950C0[8].x;
                                vp->y = D_005950C0[8].y;
                                vp->z = D_005950C0[8].z;
                                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                                if (kind == 0x15) {
                                    if (func_0053D988(res->unk10) == 1) {
                                        SEF_WeaponDispChange(i, SES_WEAPON_NO(res->unk10 & 0x7FFF), 1, 1, 1);
                                        w->flags |= 1;
                                    } else {
                                        SEF_WeaponEraseCustomMS(i, 0);
                                        w->flags |= 2;
                                    }
                                }
                                if (eff->unkA != 0xFF) {
                                    SES_ClearModelCallback(i, eff->unkA);
                                }
                                posNo = 8;
                                eff->unk9 = posNo;
                                eff->unkA = SES_SetModelCallback(i, (SesModelCallback)func_0053EE98);
                            } else {
                                body->unkE = (u16)body->unkE & 0xFFFE;
                                shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                                SEF_WeaponEraseCustomMS(i, 0);
                                func_0053EB28(i, 2);
                                SES_DELETE_UNIT_EFFECTS(eff);
                            }
                        }
                    }
                    if (waza->unk1B == 0) {
                        for (i = 0; i < 6; i++) {
                            entry = &D_005DF058[i];
                            eff = &D_005DE7D8[i];
                            if (entry->modelID != 0xFFFFFFFF) {
                                body = B3D_GetModel(entry->modelID);
                                shadow = B3D_GetModel(D_005DEFB8[i]);
                                if (i == target) {
                                    vp = &body->matrix->pos;
                                    vp->x = D_005950C0[1].x;
                                    vp->y = D_005950C0[1].y;
                                    vp->z = D_005950C0[1].z;
                                    B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                                    vp = &shadow->matrix->pos;
                                    vp->x = D_005950C0[1].x;
                                    vp->y = D_005950C0[1].y;
                                    vp->z = D_005950C0[1].z;
                                    B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                                    if (eff->unkA != 0xFF) {
                                        SES_ClearModelCallback(i, eff->unkA);
                                    }
                                    posNo = 1;
                                    eff->unk9 = posNo;
                                    eff->unkA = SES_SetModelCallback(i, (SesModelCallback)func_0053EE98);
                                } else {
                                    body->unkE = (u16)body->unkE & 0xFFFE;
                                    shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                                    SEF_WeaponEraseCustomMS(i, 0);
                                    func_0053EB28(i, 2);
                                    SES_DELETE_UNIT_EFFECTS(eff);
                                }
                            }
                        }
                    }
                }
            }
            for (j = 0; j < 11; j++) {
                D_005E0EA8[j] = 0;
            }
            if (unit < 6) {
                SNTZENEIW_ChangeCharge(unit, (s8)D_005DFD28[node->entryNo].charge);
            }
            msgArg = kind;
            INFOW_Open(0x5A, &msgArg);
            w->damageNo = 0;
            for (j = 0; j < 11; j++) {
                w->hold[j] = 0;
                w->moveUnit[j] = 0xFF;
                w->moveFrame[j] = 0.0f;
            }
            w->modelFrame = 0.0f;
            w->bgFrames = 0.0f;
            w->modelLight = SEB_GetModelLightColor();
            w->bgTarget = SEB_GetBgLightColor();
            D_005E0E9C++;
            w->bgEffect = 0xFF;
            SEC_SetStatusCameraFlag(0);
            if (waza->unk1A == 0 || waza->unk1A == 2 || waza->unk1A == 4 || waza->unk1A == 7 || waza->unk1A == 6) {
                if (kind != 9 && kind != 0x2A && kind != 0x2C && kind != 0x2D && kind != 0x2E && kind != 0x2F &&
                    kind != 0x56 && kind != 0x57 && kind != 0x6D && kind != 0x61) {
                    w->flags |= 8;
                }
            }
            if (node->kind != 0x4C) {
                if (unit < 6) {
                    side = 1;
                } else {
                    side = 0;
                }
                if (((u8 *)&D_005E0CF0)[side] != 0) {
                    s32 charge = 0;
                    if (SK_ChargeTypeCheck(kind, res->unk10, 1) == 1) {
                        charge = 4;
                    } else if (SK_ChargeTypeCheck(kind, res->unk10, 2) == 1) {
                        if (SK_ChargeTypeCheck(kind, res->unk10, 4) == 1) {
                            charge = 2;
                        } else if (SK_ChargeTypeCheck(kind, res->unk10, 8) == 1) {
                            charge = 1;
                        }
                    }
                    if (((u8 *)&D_005E0CF0)[side] & charge) {
                        w->flags |= 4;
                    }
                }
            }
            break;

        case 1: /* end: put the units back */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            if (D_005DFD28[node->entryNo + 1].kind == 0x2D && func_00553460(target, 0) == 1) {
                for (i = 0; i < 6; i++) {
                    entry = &D_005DF058[i];
                    eff = &D_005DE7D8[i];
                    B3D_GetModel(SES_GetModelID(i));
                    if (entry->modelID != 0xFFFFFFFF) {
                        body = B3D_GetModel(entry->modelID);
                        shadow = B3D_GetModel(D_005DEFB8[i]);
                        if (i == unit) {
                            if ((body->unkE & 1) && ((w->flags & 1) || waza->unk1A == 6)) {
                                num = SentoNaibu_GetSobiBuki(i, (u16 *)bukiList, (u16 *)posList);
                                for (j = 0; j < num; j++) {
                                    if (posList[j] == 0 && SES_KakutoFileLoadCheck(bukiList[j]) == 1) {
                                        SEF_WeaponDispChange(unit, SES_WEAPON_NO(bukiList[j]), 1, 0, 0);
                                        break;
                                    }
                                }
                                if (j == num) {
                                    SEF_WeaponDispChange(unit, 0xFFFF, 1, 0, 0);
                                }
                            }
                            if (SentoNaibu_ChargeHangekiChk(kind) == 0 && kind != 8 && kind != 0xA && kind != 0xC &&
                                kind != 0xF && kind != 0x5B) {
                                if (!(D_005E1C78[unit] & 1)) {
                                    func_0053C930(unit, 0, 1, 0xFF);
                                    D_005E0EA8[unit] = 1;
                                }
                            }
                            mp = &body->matrix->pos;
                            mp->x = D_005950C0[i].x;
                            mp->y = D_005950C0[i].y;
                            mp->z = D_005950C0[i].z;
                            B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                            eff->unk28 = D_005950C0[i].x;
                            eff->unk2C = D_005950C0[i].y;
                            eff->unk30 = D_005950C0[i].z;
                            if (eff->unkA != 0xFF) {
                                SES_ClearModelCallback(i, eff->unkA);
                            }
                            eff->unk9 = i;
                            eff->unkA = SES_SetModelCallback(i, (SesModelCallback)func_0053EE98);
                            body = B3D_GetModel(D_005DEFB8[i]);
                            mp = &body->matrix->pos;
                            SES_GetModelPosition(i, &pos);
                            mp->x = pos.x;
                            mp->y = pos.y;
                            mp->z = pos.z;
                            B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                        } else {
                            body->unkE |= 1;
                            shadow->unkE |= 1;
                            for (j = 0; j < 6; j++) {
                                if (SES_PLAYER_MS(i).unk22[j].type == 0) {
                                    SEF_WeaponDispChange(i, SES_WEAPON_NO(SES_PLAYER_MS(i).unk22[j].part), 1, 0, 1);
                                    break;
                                }
                            }
                            if (D_005E1C78[i] & 1) {
                                func_0053EB28(i, 0);
                            } else {
                                func_0053EB28(i, 1);
                            }
                            if (eff->flags & 1) {
                                eff->flags |= 0x80;
                            }
                            if (eff->flags & 2) {
                                eff->flags |= 0x80;
                            }
                            if (!(eff->flags & 2) && (eff->flags & 4)) {
                                eff->flags |= 0x80;
                            }
                        }
                    }
                }
                for (i = 6; i < 11; i++) {
                    eff = &D_005DE7D8[i];
                    if (!(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                        entry = &D_005DF058[i];
                        body = B3D_GetModel(entry->modelID);
                        body->unkE |= 1;
                        shadow = B3D_GetModel(D_005DEFB8[i]);
                        shadow->unkE |= 1;
                        if (func_0053D8D8(i) != 2) {
                            for (j = 0; j < 6; j++) {
                                if (SES_ENEMY_MS(i).unk22[j].type == 0) {
                                    SEF_WeaponDispChange(i, SES_WEAPON_NO(SES_ENEMY_MS(i).unk22[j].part), 1, 0, 1);
                                    break;
                                }
                            }
                        }
                        if (!(D_005E1C78[i] & 1) || func_0053D8D8(i) != 0) {
                            func_0053EB28(i, 1);
                        } else if ((D_005E1C78[i] & 2) && func_0053D8D8(i) == 0) {
                            func_0053EB28(i, 0);
                        }
                        eff = &D_005DE7D8[i];
                        if (eff->flags & 1) {
                            eff->flags |= 0x80;
                        }
                        if (eff->flags & 2) {
                            eff->flags |= 0x80;
                        }
                        if (!(eff->flags & 2) && (eff->flags & 4)) {
                            eff->flags |= 0x80;
                        }
                        mp = &body->matrix->pos;
                        mp->x = D_005950C0[i].x;
                        mp->y = D_005950C0[i].y;
                        mp->z = D_005950C0[i].z;
                        B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                        eff->unk28 = D_005950C0[i].x;
                        eff->unk2C = D_005950C0[i].y;
                        eff->unk30 = D_005950C0[i].z;
                        if (eff->unkA != 0xFF) {
                            SES_ClearModelCallback(i, eff->unkA);
                        }
                        eff->unk9 = i;
                        eff->unkA = SES_SetModelCallback(i, (SesModelCallback)func_0053EE98);
                        body = B3D_GetModel(D_005DEFB8[i]);
                        mp = &body->matrix->pos;
                        SES_GetModelPosition(i, &pos);
                        mp->x = pos.x;
                        mp->y = pos.y;
                        mp->z = pos.z;
                        B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                    }
                }
            } else if (w->flags & 8) {
                entry = &D_005DF058[unit];
                body = B3D_GetModel(entry->modelID);
                shadow = B3D_GetModel(D_005DEFB8[unit]);
                eff = &D_005DE7D8[unit];
                vp = &body->matrix->pos;
                if (unit < 6) {
                    vp->x = D_00595148[1][2].x;
                    vp->z = D_00595148[1][2].z;
                } else {
                    vp->x = D_00595148[8][1].x;
                    vp->z = D_00595148[8][1].z;
                }
                B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                vp = &shadow->matrix->pos;
                if (unit < 6) {
                    vp->x = D_00595148[1][2].x;
                    vp->z = D_00595148[1][2].z;
                } else {
                    vp->x = D_00595148[8][1].x;
                    vp->z = D_00595148[8][1].z;
                }
                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                eff->unk28 = vp->x;
                eff->unk2C = vp->y;
                eff->unk30 = vp->z;
            }
            if (w->flags & 2) {
                if (unit < 6) {
                    pms = &SES_PLAYER_MS(unit);
                    for (j = 0; j < 6; j++) {
                        if (pms->unk22[j].type == 0) {
                            SEF_WeaponDispCustomMS(unit, SES_WEAPON_NO(pms->unk22[j].part), 1, 0, 0);
                            break;
                        }
                    }
                } else if (func_0053D8D8(unit) != 2) {
                    ems = &SES_ENEMY_MS(unit);
                    for (j = 0; j < 6; j++) {
                        if (ems->unk22[j].type == 0) {
                            SEF_WeaponDispCustomMS(unit, SES_WEAPON_NO(ems->unk22[j].part), 1, 0, 0);
                            break;
                        }
                    }
                }
            }
            if (prm1 == 0) {
                if (kind == 0xF || kind == 0x5B) {
                    D_005E0CE0[unit] = 1;
                    D_005E0EA8[unit] = 0;
                    func_0053D708(unit, 9);
                } else {
                    /* the motion number is not used: the stand motion is set for every unit */
                    if (unit >= 6 && func_0053D8D8(unit) == 2) {
                        motion = 6;
                    } else {
                        motion = 0;
                    }
                    func_0053C930(unit, 0, 1, 0xFF);
                    D_005E0EA8[unit] = 1;
                }
            } else if (prm1 == 1) {
                D_005E0EA8[unit] = 2;
            }
            seKind = (unit >= 6 && kind >= 0x31) ? D_00595DC0[kind - 0x31] : kind;
            if (unit < 6) {
                se = D_00595E90[seKind];
            } else {
                se = D_00595F70[seKind];
            }
            if (D_005E0EB8[0].id == se && D_005E0EB8[0].owner == unit) {
                SNDDRV_FadeOut(D_005E0EB8[0].id, 0xF);
            } else if (D_005E0EB8[1].id == se && D_005E0EB8[1].owner == unit) {
                SNDDRV_FadeOut(D_005E0EB8[1].id, 0xF);
            }
            INFOW_Close();
            done = 1;
            break;

        case 2: /* motion */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            if (prm1 == 0) {
                if (unit < 6 || func_0053D8D8(unit) != 2) {
                    if ((u8)(prm2 - 0x12) >= 3) {
                        if ((u8)(prm2 - 0x28) < 0x20) {
                            if (kind != 0x15) {
                                if (func_0053D988(res->unk10) == 1) {
                                    SEF_WeaponDispChange(unit, SES_WEAPON_NO(res->unk10 & 0x7FFF), 1, 1, 1);
                                    w->flags |= 1;
                                } else {
                                    SEF_WeaponEraseCustomMS(unit, 0);
                                    w->flags |= 2;
                                }
                            }
                        } else if (prm2 == 0xFF) {
                            prm2 = func_0053D9F8(unit, res->unk10, 0);
                            if (kind != 0x15) {
                                if (func_0053D988(res->unk10) == 1) {
                                    SEF_WeaponDispChange(unit, SES_WEAPON_NO(res->unk10 & 0x7FFF), 1, 1, 1);
                                    w->flags |= 1;
                                } else {
                                    SEF_WeaponEraseCustomMS(unit, 0);
                                    w->flags |= 2;
                                }
                            }
                            D_005DE7D8[unit].unkC = 0;
                        }
                    }
                    func_0053C930(unit, prm2, prm3, prm4);
                    D_005E0EA8[unit] = 1;
                } else {
                    if (prm2 == 0xFF) {
                        s32 noHand;
                        ems = &SES_ENEMY_MS(unit);
                        noHand = ems->unk22[0].type == 0;
                        for (j = 0; j < 6; j++) {
                            if (ems->unk22[j].part == res->unk10) {
                                break;
                            }
                        }
                        prm2 = j + 0xE - noHand;
                        D_005DE7D8[unit].unkC = 0;
                    } else {
                        prm2 = (prm2 == 0x52) ? 0x14 : prm2;
                    }
                    func_0053C930(unit, prm2, prm3, prm4);
                    D_005E0EA8[unit] = 1;
                }
            } else if (waza->unk1B == 0) {
                if (prm2 == 0x13) {
                    if ((w->flags & 4) || res->unk174[target][0] == 25000 || D_005E0CE0[target] == 2) {
                        scale[0] = scale[1] = scale[2] = 1.0f;
                        color.r = color.g = color.b = color.a = 0xFF;
                        if (target >= 6) {
                            scale[0] = scale[1] = scale[2] = SES_ENEMY_MS(target).unk20 / 10.0f;
                        }
                        SEF_FuncRgst2(0x38, target, target, 0, scale, (u8 *)&color, 0, 0, 1);
                        func_00536820(0x13D, 1);
                    } else {
                        if (target >= 6 && func_0053D8D8(target) == 2) {
                            prm2 = motion = 6;
                        }
                        func_0053C930(target, prm2, prm3, prm4);
                        D_005E0EA8[target] = 1;
                    }
                } else {
                    func_0053C930(target, prm2, prm3, prm4);
                    D_005E0EA8[target] = 1;
                }
            } else {
                delay = 0;
                if (unit < 6) {
                    for (i = 6; i < 11; i++) {
                        if (prm1 == 2) {
                            u = teki[i - 6];
                        } else {
                            u = i;
                        }
                        if (u != 0xFF && !(D_005E1C78[u] & 1)) {
                            motion = prm2;
                            if (prm2 == 0x13) {
                                if ((w->flags & 4) || res->unk174[u][0] == 25000) {
                                    scale[0] = scale[1] = scale[2] = SES_ENEMY_MS(target).unk20 / 10.0f;
                                    color.r = color.g = color.b = color.a = 0xFF;
                                    SEF_FuncRgst2(0x38, u, u, 0, scale, (u8 *)&color, 0, delay, prm3);
                                    func_00536820(0x13D, delay);
                                    delay += prm4;
                                } else {
                                    if (func_0053D8D8(u) == 2) {
                                        motion = 6;
                                        /* never used (left over in the original) */
                                        numKind = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[target - 6].unk0].unk0;
                                    }
                                    func_0053C930(u, motion, prm3, delay);
                                    D_005E0EA8[u] = 1;
                                    delay += prm4;
                                }
                            } else {
                                func_0053C930(u, prm2, prm3, delay);
                                D_005E0EA8[u] = 1;
                                delay += prm4;
                            }
                        }
                    }
                } else {
                    for (i = 0; i < 6; i++) {
                        if (prm1 == 2) {
                            u = zenei[i];
                        } else {
                            u = i;
                        }
                        if (u != 0xFF && !(D_005E1C78[u] & 1)) {
                            if ((u8)(prm2 - 0x12) < 3) {
                                if ((w->flags & 4) || res->unk174[u][0] == 25000) {
                                    scale[0] = scale[1] = scale[2] = 1.0f;
                                    color.r = color.g = color.b = color.a = 0xFF;
                                    SEF_FuncRgst2(0x38, u, u, 0, scale, (u8 *)&color, 0, delay, prm3);
                                    func_00536820(0x13D, delay);
                                    delay += prm4;
                                } else {
                                    func_0053C930(u, prm2, prm3, delay);
                                    D_005E0EA8[u] = 1;
                                    delay += prm4;
                                }
                            } else {
                                func_0053C930(u, prm2, prm3, delay);
                                D_005E0EA8[u] = 1;
                                delay += prm4;
                            }
                        }
                    }
                }
            }
            break;

        case 3: /* effect */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            prm5 = *D_005E0E9C++;
            scale[0] = scale[1] = scale[2] = 1.0f;
            color.r = color.g = color.b = color.a = 0xFF;
            if (prm1 == 0) {
                if ((u8)(prm2 + 0x45) < 6) {
                    func_00553040(unit, prm2, prm3);
                } else {
                    if (prm2 == 0x8D || prm2 == 0x8F || prm2 == 0x91 || prm2 == 0x93 || prm2 == 0x94 || prm2 == 0x95 ||
                        prm2 == 0x96 || prm2 == 0x98 || prm2 == 0x99 || prm2 == 0x9A || prm2 == 0x9B) {
                        weapon = &GLB_DATA->unkBFA8[SES_WEAPON_NO(res->unk10 & 0x7FFF)];
                        if (unit < 6 || func_0053D8D8(unit) != 2) {
                            tech = res->unk10;
                            wno = SES_WEAPON_NO(tech & 0x7FFF);
                            if (tech & 0x8000) {
                                if (wno - 0xB9 < 0x16U) {
                                    wno += 0x115;
                                } else if (wno - 0x17 < 0x16U) {
                                    wno += 0x1A1;
                                }
                            }
                            SEF_FuncRgst(prm2, unit, unit, wno, 0, prm3, prm4);
                            if ((weapon->unk1B >= 2 && weapon->unkE - 2 < 2U) || (res->unk10 & 0x7FFF) == 0x20C) {
                                SEF_FuncRgst(prm2, unit, unit, wno, 1, prm3, prm4);
                            }
                        } else {
                            if (kind == 0x40 || kind == 0x43) {
                                n = 8;
                            } else if (kind == 0x3C || kind == 0x3E) {
                                n = 4;
                            } else {
                                n = weapon->unk1B;
                            }
                            for (j = 0; j < n; j++) {
                                SEF_FuncRgst(prm2, unit, unit, SES_WEAPON_NO(res->unk10 & 0x7FFF), j, prm3, prm4);
                            }
                        }
                    } else if (prm2 == 0xB5) {
                        w->bgEffect = SEF_FuncRgst2(0xB5, unit, unit, 0, scale, (u8 *)&color, 0, prm3, prm4);
                    } else {
                        if (unit >= 6 && useScale == 1 && (u8)(prm2 + 0x55) >= 3) {
                            scale[0] = scale[1] = scale[2] = SES_ENEMY_MS(unit).unk20 / 10.0f;
                        }
                        SEF_FuncRgst2(prm2, unit, unit, 0, scale, (u8 *)&color, 0, prm3, prm4);
                    }
                }
            } else if (waza->unk1B == 0) {
                if (prm2 == 6) {
                    func_0053E4B0(target, unit, 6, prm5, prm4);
                } else {
                    if (target >= 6 && useScale == 1 && (u8)(prm2 + 0x61) >= 4 && prm2 != 0xB1 && prm2 != 0xB4) {
                        scale[0] = scale[1] = scale[2] = SES_ENEMY_MS(target).unk20 / 10.0f;
                    }
                    SEF_FuncRgst2(prm2, target, target, 0, scale, (u8 *)&color, 0, prm3, prm4);
                }
            } else {
                s32 side;
                delay = prm3;
                if (kind == 0x27) {
                    if (unit < 6) side = 0; else side = 1;
                } else {
                    if (unit < 6) side = 1; else side = 0;
                }
                if (side == 1) {
                    if (prm2 == 7) {
                        func_0053EA20(unit, target, 7, prm3, prm4);
                    } else {
                        for (i = 6; i < 11; i++) {
                            if (prm1 == 2) {
                                u = teki[i - 6];
                            } else {
                                u = i;
                            }
                            if (u != 0xFF && !(D_005E1C78[u] & 1)) {
                                if (prm2 == 6) {
                                    func_0053E4B0(u, u, 6, delay, prm4);
                                } else {
                                    if (useScale == 1) {
                                        scale[0] = scale[1] = scale[2] = SES_ENEMY_MS(u).unk20 / 10.0f;
                                    }
                                    SEF_FuncRgst2(prm2, u, u, 0, scale, (u8 *)&color, 0, delay, prm4);
                                }
                                delay += prm5;
                            }
                        }
                    }
                } else if (prm2 == 7) {
                    func_0053EA20(unit, target, 7, prm3, prm4);
                } else {
                    for (i = 0; i < 6; i++) {
                        if (prm1 == 2) {
                            u = zenei[i];
                        } else {
                            u = i;
                        }
                        if (u != 0xFF && !(D_005E1C78[u] & 1)) {
                            if (prm2 == 6) {
                                func_0053E4B0(u, u, 6, delay, prm4);
                            } else {
                                SEF_FuncRgst2(prm2, u, u, 0, scale, (u8 *)&color, 0, delay, prm4);
                            }
                            delay += prm5;
                        }
                    }
                }
            }
            break;

        case 4: /* camera */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            if (prm1 == 0) {
                if (unit < 6) {
                    SEC_StartEnshutsuCamera(prm2, unit, unit, node->unk6, 0);
                } else {
                    SEC_StartEnshutsuCamera(prm2, unit, unit, node->unk6, 0);
                }
            } else if (prm1 == 1) {
                if (waza->unk1B == 0) {
                    if (target < 6) {
                        SEC_StartEnshutsuCamera(prm2, target, target, node->unk6, 0);
                    } else {
                        SEC_StartEnshutsuCamera(prm2, target, target, node->unk6, 0);
                    }
                } else if (unit < 6) {
                    SEC_StartEnshutsuCamera(prm2, target, 0xC, node->unk6, 0);
                } else {
                    SEC_StartEnshutsuCamera(prm2, target, 0xB, node->unk6, 0);
                }
            } else if (prm1 == 3) {
                if (unit < 6) {
                    SEC_StartEnshutsuCamera(prm2, unit, 0xB, node->unk6, 0);
                } else {
                    SEC_StartEnshutsuCamera(prm2, unit, 0xC, node->unk6, 0);
                }
            }
            break;

        case 5: /* hide units */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            if (prm1 == 6) {
                if (unit < 6) {
                    for (i = 0; i < 6; i++) {
                        eff = &D_005DE7D8[i];
                        entry = &D_005DF058[i];
                        body = B3D_GetModel(entry->modelID);
                        body->unkE = (u16)body->unkE & 0xFFFE;
                        shadow = B3D_GetModel(D_005DEFB8[i]);
                        shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                        SEF_WeaponEraseCustomMS(i, 0);
                        func_0053EB28(i, 2);
                        SES_DELETE_UNIT_EFFECTS(eff);
                    }
                } else {
                    for (i = 6; i < 11; i++) {
                        if (!(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                            eff = &D_005DE7D8[i];
                            entry = &D_005DF058[i];
                            body = B3D_GetModel(entry->modelID);
                            body->unkE = (u16)body->unkE & 0xFFFE;
                            shadow = B3D_GetModel(D_005DEFB8[i]);
                            shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                            SEF_WeaponEraseCustomMS(i, 0);
                            func_0053EB28(i, 2);
                            SES_DELETE_UNIT_EFFECTS(eff);
                        }
                    }
                }
            } else if (prm1 == 0) {
                eff = &D_005DE7D8[unit];
                entry = &D_005DF058[unit];
                body = B3D_GetModel(entry->modelID);
                body->unkE = (u16)body->unkE & 0xFFFE;
                shadow = B3D_GetModel(D_005DEFB8[unit]);
                shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                if (w->flags & 1) {
                    SEF_WeaponEraseCustomMS(unit, 1);
                } else {
                    SEF_WeaponEraseCustomMS(unit, 0);
                }
                func_0053EB28(unit, 2);
                SES_DELETE_UNIT_EFFECTS(eff);
            } else if (waza->unk1B == 0) {
                eff = &D_005DE7D8[target];
                entry = &D_005DF058[target];
                body = B3D_GetModel(entry->modelID);
                body->unkE = (u16)body->unkE & 0xFFFE;
                shadow = B3D_GetModel(D_005DEFB8[target]);
                shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                SEF_WeaponEraseCustomMS(target, 0);
                func_0053EB28(target, 2);
                SES_DELETE_UNIT_EFFECTS(eff);
            } else if (unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (!(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                        eff = &D_005DE7D8[i];
                        entry = &D_005DF058[i];
                        body = B3D_GetModel(entry->modelID);
                        body->unkE = (u16)body->unkE & 0xFFFE;
                        shadow = B3D_GetModel(D_005DEFB8[i]);
                        shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                        SEF_WeaponEraseCustomMS(i, 0);
                        func_0053EB28(i, 2);
                        SES_DELETE_UNIT_EFFECTS(eff);
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    entry = &D_005DF058[i];
                        if (entry->modelID != 0xFFFFFFFF) {
                        eff = &D_005DE7D8[i];
                        body = B3D_GetModel(entry->modelID);
                        body->unkE = (u16)body->unkE & 0xFFFE;
                        shadow = B3D_GetModel(D_005DEFB8[i]);
                        shadow->unkE = (u16)shadow->unkE & 0xFFFE;
                        SEF_WeaponEraseCustomMS(i, 0);
                        func_0053EB28(i, 2);
                        SES_DELETE_UNIT_EFFECTS(eff);
                    }
                }
            }
            break;

        case 6: /* show units */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            if (prm1 == 0) {
                eff = &D_005DE7D8[unit];
                entry = &D_005DF058[unit];
                body = B3D_GetModel(entry->modelID);
                body->unkE |= 1;
                shadow = B3D_GetModel(D_005DEFB8[unit]);
                shadow->unkE |= 1;
                if (w->flags & 1) {
                    if (func_0053D988(res->unk10) == 1) {
                        SEF_WeaponDispChange(unit, SES_WEAPON_NO(res->unk10 & 0x7FFF), 1, 1, 1);
                        w->flags |= 1;
                    }
                } else if (unit < 6) {
                    for (j = 0; j < 6; j++) {
                        if (SES_PLAYER_MS(unit).unk22[j].type == 0) {
                            SEF_WeaponDispChange(unit, SES_WEAPON_NO(SES_PLAYER_MS(unit).unk22[j].part), 1, 0, 1);
                            break;
                        }
                    }
                } else if (func_0053D8D8(unit) != 2) {
                    for (j = 0; j < 6; j++) {
                        if (SES_ENEMY_MS(unit).unk22[j].type == 0) {
                            SEF_WeaponDispChange(unit, SES_WEAPON_NO(SES_ENEMY_MS(unit).unk22[j].part), 1, 0, 1);
                            break;
                        }
                    }
                }
                if (unit < 6) {
                    if (D_005E1C78[unit] & 1) {
                        func_0053EB28(unit, 0);
                    } else {
                        func_0053EB28(unit, 1);
                    }
                } else if (!(D_005E1C78[unit] & 1) || func_0053D8D8(unit) != 0) {
                    func_0053EB28(unit, 1);
                } else if ((D_005E1C78[unit] & 2) && func_0053D8D8(unit) == 0) {
                    func_0053EB28(unit, 0);
                }
                SES_RGST_UNIT_EFFECTS(eff, unit);
            } else if (waza->unk1B == 0) {
                eff = &D_005DE7D8[target];
                entry = &D_005DF058[target];
                body = B3D_GetModel(entry->modelID);
                body->unkE |= 1;
                shadow = B3D_GetModel(D_005DEFB8[target]);
                shadow->unkE |= 1;
                if (target < 6) {
                    for (j = 0; j < 6; j++) {
                        if (SES_PLAYER_MS(target).unk22[j].type == 0) {
                            SEF_WeaponDispChange(target, SES_WEAPON_NO(SES_PLAYER_MS(target).unk22[j].part), 1, 0, 1);
                            break;
                        }
                    }
                } else if (func_0053D8D8(target) != 2) {
                    for (j = 0; j < 6; j++) {
                        if (SES_ENEMY_MS(target).unk22[j].type == 0) {
                            SEF_WeaponDispChange(target, SES_WEAPON_NO(SES_ENEMY_MS(target).unk22[j].part), 1, 0, 1);
                            break;
                        }
                    }
                }
                if (target < 6) {
                    if (D_005E1C78[target] & 1) {
                        func_0053EB28(target, 0);
                    } else {
                        func_0053EB28(target, 1);
                    }
                } else if (!(D_005E1C78[target] & 1) || func_0053D8D8(target) != 0) {
                    func_0053EB28(target, 1);
                } else if ((D_005E1C78[target] & 2) && func_0053D8D8(target) == 0) {
                    func_0053EB28(target, 0);
                }
                SES_RGST_UNIT_EFFECTS(eff, target);
            } else if (unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (!(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                        eff = &D_005DE7D8[i];
                        entry = &D_005DF058[i];
                        body = B3D_GetModel(entry->modelID);
                        body->unkE |= 1;
                        shadow = B3D_GetModel(D_005DEFB8[i]);
                        shadow->unkE |= 1;
                        if (func_0053D8D8(i) != 2) {
                            for (j = 0; j < 6; j++) {
                                if (SES_ENEMY_MS(i).unk22[j].type == 0) {
                                    SEF_WeaponDispChange(i, SES_WEAPON_NO(SES_ENEMY_MS(i).unk22[j].part), 1, 0, 1);
                                    break;
                                }
                            }
                        }
                        if (!(D_005E1C78[i] & 1) || func_0053D8D8(i) != 0) {
                            func_0053EB28(i, 1);
                        } else if ((D_005E1C78[i] & 2) && func_0053D8D8(i) == 0) {
                            func_0053EB28(i, 0);
                        }
                        SES_RGST_UNIT_EFFECTS(eff, i);
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    entry = &D_005DF058[i];
                        if (entry->modelID != 0xFFFFFFFF) {
                        eff = &D_005DE7D8[i];
                        body = B3D_GetModel(entry->modelID);
                        body->unkE |= 1;
                        shadow = B3D_GetModel(D_005DEFB8[i]);
                        shadow->unkE |= 1;
                        for (j = 0; j < 6; j++) {
                            if (SES_PLAYER_MS(i).unk22[j].type == 0) {
                                SEF_WeaponDispChange(i, SES_WEAPON_NO(SES_PLAYER_MS(i).unk22[j].part), 1, 0, 1);
                                break;
                            }
                        }
                        if (D_005E1C78[i] & 1) {
                            func_0053EB28(i, 0);
                        } else {
                            func_0053EB28(i, 1);
                        }
                        SES_RGST_UNIT_EFFECTS(eff, i);
                    }
                }
            }
            break;

        case 7: /* sound */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            if (prm1 == 0) {
                seKind = (unit >= 6 && kind >= 0x31) ? D_00595DC0[kind - 0x31] : kind;
                if (unit < 6) {
                    se = D_00595E90[seKind];
                } else {
                    se = D_00595F70[seKind];
                }
                if (D_005E0EB8[0].id == se && D_005E0EB8[0].owner == unit) {
                    if (SNDDRV_RegistSndData_USR(D_005E0EB8[0].id, 0, 0) == 0) {
                        SNDDRV_StartSound(D_005E0EB8[0].id);
                    } else {
                        D_005E0E9C -= 4;
                        goto wait;
                    }
                } else if (D_005E0EB8[1].id == se && D_005E0EB8[1].owner == unit) {
                    if (SNDDRV_RegistSndData_USR(D_005E0EB8[1].id, 0, 0) == 0) {
                        SNDDRV_StartSound(D_005E0EB8[1].id);
                    } else {
                        D_005E0E9C -= 4;
                        goto wait;
                    }
                }
            } else {
                func_00536820(prm2 + 0xFC, prm3);
            }
            break;

        case 8: /* model light color */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            SEB_SetModelLightColor(prm1, prm2, prm3, prm4);
            break;

        case 9: /* model light fade */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            prm5 = *D_005E0E9C++;
            color = SEB_GetModelLightColor();
            w->modelCol[0] = color.r;
            w->modelCol[1] = color.g;
            w->modelCol[2] = color.b;
            w->modelCol[3] = color.a;
            w->modelStep[0] = (prm1 - w->modelCol[0]) / prm5;
            w->modelStep[1] = (prm2 - w->modelCol[1]) / prm5;
            w->modelStep[2] = (prm3 - w->modelCol[2]) / prm5;
            w->modelStep[3] = (prm4 - w->modelCol[3]) / prm5;
            w->modelFrame = prm5;
            break;

        case 10: /* model light fade back */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            color = SEB_GetModelLightColor();
            w->modelCol[0] = color.r;
            w->modelCol[1] = color.g;
            w->modelCol[2] = color.b;
            w->modelCol[3] = color.a;
            w->modelStep[0] = (w->modelLight.r - w->modelCol[0]) / prm1;
            w->modelStep[1] = (w->modelLight.g - w->modelCol[1]) / prm1;
            w->modelStep[2] = (w->modelLight.b - w->modelCol[2]) / prm1;
            w->modelStep[3] = (w->modelLight.a - w->modelCol[3]) / prm1;
            w->modelFrame = prm1;
            break;

        case 11: /* background light fade */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            prm5 = *D_005E0E9C++;
            color = SEB_GetBgLightColor();
            w->bgColor[0] = color.r;
            w->bgColor[1] = color.g;
            w->bgColor[2] = color.b;
            w->bgColor[3] = color.a;
            w->bgStep[0] = (prm1 - w->bgColor[0]) / prm5;
            w->bgStep[1] = (prm2 - w->bgColor[1]) / prm5;
            w->bgStep[2] = (prm3 - w->bgColor[2]) / prm5;
            w->bgStep[3] = (prm4 - w->bgColor[3]) / prm5;
            w->bgFrames = prm5;
            break;

        case 12: /* background light fade back */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            color = SEB_GetBgLightColor();
            w->bgColor[0] = color.r;
            w->bgColor[1] = color.g;
            w->bgColor[2] = color.b;
            w->bgColor[3] = color.a;
            w->bgStep[0] = (w->bgTarget.r - w->bgColor[0]) / prm1;
            w->bgStep[1] = (w->bgTarget.g - w->bgColor[1]) / prm1;
            w->bgStep[2] = (w->bgTarget.b - w->bgColor[2]) / prm1;
            w->bgStep[3] = (w->bgTarget.a - w->bgColor[3]) / prm1;
            w->bgFrames = prm1;
            break;

        case 13: /* blur start */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            SWEF_BlurStart(prm1);
            break;

        case 14: /* blur stop, waits until it is gone */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            if (SWEF_BlurStop(prm1) == 0) {
                D_005E0E9C -= 2;
                goto wait;
            }
            break;

        case 15: /* damage numbers and status */
            {
            s32 nextDelay;   /* delay of the next unit's numbers */
            count = 0;
            total = 0;
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            if (prm1 == 4) {
                dk = &D_0059C6E2[kind];
                SEF_DamageNumDisp(unit, dk->kind[w->damageNo], 0, 0xB, 0);
                if (dk->flag == 1) {
                    mask = 1;
                    nt = 0;
                    line = 0;
                    for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                        if (res->unk3C[unit] & mask) {
                            if (bitNo < 21) {
                                msList[line++] = D_005960A0[bitNo];
                            } else {
                                charaList[nt++] = D_005960A0[bitNo];
                            }
                        }
                    }
                    msList[line] = charaList[nt] = -1;
                    if (unit < 6) {
                        SNTZENEIW_SetMSStatus(unit, msList);
                        SNTSTW_SetMSStatus(unit, msList);
                        SNTZENEIW_SetCharaStatus(unit, charaList);
                    } else {
                        SNTANALYSEW_SetMSStatus(unit, msList);
                        SNTANALYSEW_SetCharaStatus(unit, charaList);
                    }
                }
                w->damageNo++;
            } else if (prm1 == 5) {
                dk = &D_0059C6E2[kind];
                SEF_DamageNumDisp(target, dk->kind[w->damageNo], 0, 1, 0);
                if (dk->flag == 1) {
                    mask = 1;
                    nt = 0;
                    line = 0;
                    for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                        if (res->unk3C[target] & mask) {
                            if (bitNo < 21) {
                                msList[line++] = D_005960A0[bitNo];
                            } else {
                                charaList[nt++] = D_005960A0[bitNo];
                            }
                        }
                    }
                    msList[line] = charaList[nt] = -1;
                    if (target < 6) {
                        SNTZENEIW_SetMSStatus(target, msList);
                        SNTSTW_SetMSStatus(target, msList);
                        SNTZENEIW_SetCharaStatus(target, charaList);
                    } else {
                        SNTANALYSEW_SetMSStatus(target, msList);
                        SNTANALYSEW_SetCharaStatus(target, charaList);
                    }
                }
                w->damageNo++;
            } else if (prm1 == 0) {
                s32 (*dmgTbl)[12];
                /* damage to the acting unit itself */
                if (w->flags & 4) {
                    SEF_DamageNumDisp(unit, 1, 0, delay, 0);
                } else if (dmgTbl = res->unk174, dmg = dmgTbl[unit], *dmg == 10000) {
                    SEF_DamageNumDisp(unit, 4, 0, delay, 0);
                } else if (*dmg == 20000) {
                    SEF_DamageNumDisp(unit, 2, 0, delay, 0);
                } else if (D_005E0CE0[unit] == 2) {
                    SEF_DamageNumDisp(unit, 1, 0, delay, 0);
                } else {
                    if (res->hit[unit][0] == 0xE || res->hit[unit][0] == 0x13) {
                        count = 1;
                        SEF_DamageNumDisp(target, 0, *dmg, delay, 0);
                        total = *dmg;
                    } else {
                        count = 1;
                        numKind = 0x4000;
                        if (res->unkA38[unit][0] != 0) {
                            numKind = 0x12;
                        }
                        SEF_DamageNumDisp(unit, numKind, *dmg, delay, 0);
                        total = *dmg;
                    }
                }
                delay = 10;
                mask = 1;
                line = 0;
                for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                    if (res->unk828[unit][0] & mask) {
                        SES_STATUS_KIND(numKind, mask);
                        if (numKind != 0) {
                            numKind |= 0x8000;
                            SEF_DamageNumDisp(target, numKind, 0, delay, line);
                            delay += 2;
                            line++;
                        }
                    }
                }
                if (unit < 6) {
                    SNTZENEIW_ChangeHP(unit, res->hp[target][0]);
                } else {
                    SNTANALYSEW_SetEnemyHP(unit, res->hp[target][0]);
                }
            } else {
                delay = prm2 + 1;
                if (waza->unk1B == 0) {
                    s32 (*dmgTbl)[12];
                    if ((w->flags & 4) || (dmgTbl = res->unk174, dmg = dmgTbl[target], *dmg == 25000)) {
                        SEF_DamageNumDisp(target, 1, 0, delay, 0);
                    } else {
                        if (*dmg == 10000) {
                            SEF_DamageNumDisp(target, 4, 0, delay, 0);
                        } else if (*dmg == 20000) {
                            SEF_DamageNumDisp(target, 2, 0, delay, 0);
                        } else if (D_005E0CE0[target] == 2) {
                            SEF_DamageNumDisp(target, 1, 0, delay, 0);
                        } else {
                            if (res->hit[target][0] == 0xE || res->hit[target][0] == 0x13) {
                                count = 1;
                                SEF_DamageNumDisp(target, 0, *dmg, delay, 0);
                                total = *dmg;
                            } else {
                                count = 1;
                                numKind = 0x4000;
                                if (res->unkA38[target][0] != 0) {
                                    numKind = 0x12;
                                }
                                SEF_DamageNumDisp(target, numKind, *dmg, delay, 0);
                                total = *dmg;
                            }
                        }
                    }
                    delay = 10;
                    mask = 1;
                    line = 0;
                    for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                        if (res->unk828[target][0] & mask) {
                            SES_STATUS_KIND(numKind, mask);
                            if (numKind != 0) {
                                numKind |= 0x8000;
                                SEF_DamageNumDisp(target, numKind, 0, delay, line);
                                delay += 2;
                                line++;
                            }
                        }
                    }
                    if (target < 6) {
                        SNTZENEIW_ChangeHP(target, res->hp[target][0]);
                    } else {
                        SNTANALYSEW_SetEnemyHP(target, res->hp[target][0]);
                    }
                    mask = 1;
                    nt = 0;
                    line = 0;
                    for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                        if (res->unk3C[target] & mask) {
                            if (bitNo < 21) {
                                msList[line++] = D_005960A0[bitNo];
                            } else {
                                charaList[nt++] = D_005960A0[bitNo];
                            }
                        }
                    }
                    msList[line] = charaList[nt] = -1;
                    if (target < 6) {
                        SNTZENEIW_SetMSStatus(target, msList);
                        SNTSTW_SetMSStatus(target, msList);
                        SNTZENEIW_SetCharaStatus(target, charaList);
                    } else {
                        SNTANALYSEW_SetMSStatus(target, msList);
                        SNTANALYSEW_SetCharaStatus(target, charaList);
                    }
                    if (res->unk828[target][0] != 0) {
                        eff = &D_005DE7D8[target];
                        if (res->unk828[target][0] & 1) {
                            eff->effect[0] = SEF_FuncRgst(0x1E, target, target, 0, 0, 0, -1);
                            eff->flags |= 1;
                        }
                        if (res->unk828[target][0] & 4) {
                            eff->effect[1] = SEF_FuncRgst(0x1F, target, target, 0, 0, 0, -1);
                            eff->flags |= 2;
                            D_005E0CE0[target] = 0;
                            if (eff->flags & 4) {
                                if (eff->effect[2] != 0xFF) {
                                    SEF_FuncDelete(eff->effect[2]);
                                    eff->effect[2] = 0xFF;
                                }
                            }
                        }
                        if (res->unk828[target][0] & 2) {
                            eff->flags |= 4;
                            if (eff->effect[1] == 0xFF && !(eff->flags & 2)) {
                                eff->effect[2] = SEF_FuncRgst(0x20, target, target, 0, 0, 0, -1);
                            }
                        }
                        if (res->unk828[target][0] & 0x800000) {
                            eff->flags |= 8;
                            D_005E0CE0[target] = 0;
                        }
                    }
                } else {
                    delay = 1;
                    if (unit < 6) {
                        for (i = 6; i < 11; i++) {
                            if (prm1 == 2) {
                                u = teki[i - 6];
                            } else {
                                u = i;
                            }
                            if (u != 0xFF && !(D_005E1C78[u] & 1)) {
                                s32 (*dmgTbl)[12];
                                if ((w->flags & 4) || (dmgTbl = res->unk174, unitDmg = dmgTbl[u], *unitDmg == 25000)) {
                                    SEF_DamageNumDisp(u, 1, 0, delay, 0);
                                } else {
                                    if (*unitDmg == 10000) {
                                        SEF_DamageNumDisp(u, 4, 0, delay, 0);
                                    } else if (*unitDmg == 20000) {
                                        SEF_DamageNumDisp(u, 2, 0, delay, 0);
                                    } else if (D_005E0CE0[u] == 2) {
                                        SEF_DamageNumDisp(u, 1, 0, delay, 0);
                                    } else {
                                        if (res->hit[u][0] == 0xE || res->hit[u][0] == 0x13) {
                                            count++;
                                            SEF_DamageNumDisp(u, 0, *unitDmg, 0, 0);
                                            total += *unitDmg;
                                        } else {
                                            count++;
                                            numKind = 0x4000;
                                            if (res->unkA38[u][0] != 0) {
                                                numKind = 0x12;
                                            }
                                            SEF_DamageNumDisp(u, numKind, *unitDmg, delay, 0);
                                            total += *unitDmg;
                                        }
                                    }
                                }
                                delay = 10;
                                mask = 1;
                                line = 0;
                                for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                                    if (res->unk828[u][0] & mask) {
                                        SES_STATUS_KIND(numKind, mask);
                                        if (numKind != 0) {
                                            numKind |= 0x8000;
                                            SEF_DamageNumDisp(u, numKind, 0, delay, line);
                                            delay += 2;
                                            line++;
                                        }
                                    }
                                }
                                nextDelay = delay + prm2;
                                SNTANALYSEW_SetEnemyHP(u, res->hp[u][0]);
                                mask = 1;
                                nt = 0;
                                line = 0;
                                for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                                    if (res->unk3C[u] & mask) {
                                        if (bitNo < 21) {
                                            msList[line++] = D_005960A0[bitNo];
                                        } else {
                                            charaList[nt++] = D_005960A0[bitNo];
                                        }
                                    }
                                }
                                msList[line] = charaList[nt] = -1;
                                SNTANALYSEW_SetMSStatus(u, msList);
                                SNTANALYSEW_SetCharaStatus(u, charaList);
                                if (res->unk828[u][0] != 0) {
                                    eff = &D_005DE7D8[u];
                                    if (res->unk828[u][0] & 1) {
                                        eff->effect[0] = SEF_FuncRgst(0x1E, u, u, 0, 0, 0, -1);
                                        eff->flags |= 1;
                                    }
                                    if (res->unk828[u][0] & 4) {
                                        eff->effect[1] = SEF_FuncRgst(0x1F, u, u, 0, 0, 0, -1);
                                        eff->flags |= 2;
                                        D_005E0CE0[u] = 0;
                                        if (eff->flags & 4) {
                                            if (eff->effect[2] != 0xFF) {
                                                SEF_FuncDelete(eff->effect[2]);
                                                eff->effect[2] = 0xFF;
                                            }
                                        }
                                    }
                                    if (res->unk828[u][0] & 2) {
                                        eff->flags |= 4;
                                        if (eff->effect[1] == 0xFF && !(eff->flags & 2)) {
                                            eff->effect[2] = SEF_FuncRgst(0x20, u, u, 0, 0, 0, -1);
                                        }
                                    }
                                    if (res->unk828[u][0] & 0x800000) {
                                        eff->flags |= 8;
                                        D_005E0CE0[u] = 0;
                                    }
                                }
                                delay = nextDelay;
                            }
                        }
                    } else {
                        for (i = 0; i < 6; i++) {
                            if (prm1 == 2) {
                                u = zenei[i];
                            } else {
                                u = i;
                            }
                            if (u != 0xFF && !(D_005E1C78[u] & 1)) {
                                s32 (*dmgTbl)[12];
                                if ((w->flags & 4) || (dmgTbl = res->unk174, unitDmg = dmgTbl[u], *unitDmg == 25000)) {
                                    SEF_DamageNumDisp(u, 1, 0, delay, 0);
                                } else {
                                    if (*unitDmg == 10000) {
                                        SEF_DamageNumDisp(u, 4, 0, delay, 0);
                                    } else if (*unitDmg == 20000) {
                                        SEF_DamageNumDisp(u, 2, 0, delay, 0);
                                    } else if (D_005E0CE0[u] == 2) {
                                        SEF_DamageNumDisp(u, 1, 0, delay, 0);
                                    } else {
                                        if (res->hit[u][0] == 0xE || res->hit[u][0] == 0x13) {
                                            count++;
                                            SEF_DamageNumDisp(u, 0, *unitDmg, 0, 0);
                                            total += *unitDmg;
                                        } else {
                                            count++;
                                            numKind = 0x4000;
                                            if (res->unkA38[u][0] != 0) {
                                                numKind = 0x12;
                                            }
                                            SEF_DamageNumDisp(u, numKind, *unitDmg, delay, 0);
                                            total += *unitDmg;
                                        }
                                    }
                                }
                                delay = 10;
                                mask = 1;
                                line = 0;
                                for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                                    if (res->unk828[u][0] & mask) {
                                        SES_STATUS_KIND(numKind, mask);
                                        if (numKind != 0) {
                                            numKind |= 0x8000;
                                            SEF_DamageNumDisp(u, numKind, 0, delay, line);
                                            delay += 2;
                                            line++;
                                        }
                                    }
                                }
                                nextDelay = delay + prm2;
                                SNTZENEIW_ChangeHP(u, res->hp[u][0]);
                                mask = 1;
                                nt = 0;
                                line = 0;
                                for (bitNo = 0; bitNo < 32; bitNo++, mask <<= 1) {
                                    if (res->unk3C[u] & mask) {
                                        if (bitNo < 21) {
                                            msList[line++] = D_005960A0[bitNo];
                                        } else {
                                            charaList[nt++] = D_005960A0[bitNo];
                                        }
                                    }
                                }
                                msList[line] = charaList[nt] = -1;
                                SNTZENEIW_SetMSStatus(u, msList);
                                SNTSTW_SetMSStatus(u, msList);
                                SNTZENEIW_SetCharaStatus(u, charaList);
                                if (res->unk828[u][0] != 0) {
                                    eff = &D_005DE7D8[u];
                                    if (res->unk828[u][0] & 1) {
                                        eff->effect[0] = SEF_FuncRgst(0x1E, u, u, 0, 0, 0, -1);
                                        eff->flags |= 1;
                                    }
                                    if (res->unk828[u][0] & 4) {
                                        eff->effect[1] = SEF_FuncRgst(0x1F, u, u, 0, 0, 0, -1);
                                        eff->flags |= 2;
                                        D_005E0CE0[u] = 0;
                                        if (eff->flags & 4) {
                                            if (eff->effect[2] != 0xFF) {
                                                SEF_FuncDelete(eff->effect[2]);
                                                eff->effect[2] = 0xFF;
                                            }
                                        }
                                    }
                                    if (res->unk828[u][0] & 2) {
                                        eff->flags |= 4;
                                        if (eff->effect[1] == 0xFF && !(eff->flags & 2)) {
                                            eff->effect[2] = SEF_FuncRgst(0x20, u, u, 0, 0, 0, -1);
                                        }
                                    }
                                    if (res->unk828[u][0] & 0x800000) {
                                        eff->flags |= 8;
                                        D_005E0CE0[u] = 0;
                                    }
                                }
                                delay = nextDelay;
                            }
                        }
                    }
                }
            }
            if (count == 1) {
                INFOW_Open(-1, NULL);
                INFOW_SetDamageMessage(0, total);
            } else if (count >= 2) {
                INFOW_Open(-1, NULL);
                INFOW_SetDamageMessage(1, total / count);
            }
            }
            break;

        case 16: /* move units */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            prm5 = *D_005E0E9C++;
            if (prm1 == 0) {
                for (k = 0; k < 11; k++) {
                    if (w->moveUnit[k] == 0xFF) {
                        break;
                    }
                }
                w->moveStep[k].x = prm2 / (f32)prm5;
                w->moveStep[k].y = prm3 / (f32)prm5;
                if (unit < 6) {
                    w->moveStep[k].z = prm4 / (f32)prm5;
                } else {
                    w->moveStep[k].z = -(f32)prm4 / (f32)prm5;
                }
                w->moveUnit[k] = unit;
                w->moveFrame[k] = prm5;
            } else if (waza->unk1B == 0) {
                for (k = 0; k < 11; k++) {
                    if (w->moveUnit[k] == 0xFF) {
                        break;
                    }
                }
                w->moveStep[k].x = prm2 / (f32)prm5;
                w->moveStep[k].y = prm3 / (f32)prm5;
                if (unit < 6) {
                    w->moveStep[k].z = -(f32)prm4 / (f32)prm5;
                } else {
                    w->moveStep[k].z = prm4 / (f32)prm5;
                }
                w->moveUnit[k] = target;
                w->moveFrame[k] = prm5;
            } else if (unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        for (k = 0; k < 11; k++) {
                            if (w->moveUnit[k] == 0xFF) {
                                break;
                            }
                        }
                        w->moveStep[k].x = prm2 / (f32)prm5;
                        w->moveStep[k].y = prm3 / (f32)prm5;
                        w->moveStep[k].z = -(f32)prm4 / (f32)prm5;
                        w->moveUnit[k] = target;
                        w->moveFrame[k] = prm5;
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        for (k = 0; k < 11; k++) {
                            if (w->moveUnit[k] == 0xFF) {
                                break;
                            }
                        }
                        w->moveStep[k].x = prm2 / (f32)prm5;
                        w->moveStep[k].y = prm3 / (f32)prm5;
                        w->moveStep[k].z = prm4 / (f32)prm5;
                        w->moveUnit[k] = target;
                        w->moveFrame[k] = prm5;
                    }
                }
            }
            break;

        case 17: /* weapon effect */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            prm5 = *D_005E0E9C++;
            func_0053DC70(prm2, unit, res->unk10, prm3, prm4, prm5);
            break;

        case 18: /* play speed */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            if (prm2 == 100) {
                speed = 1.0f;
            } else if (prm2 == 50) {
                speed = 0.5f;
            }
            if (prm1 & 1) {
                sesPlaySpeed = speed;
            }
            if (prm1 & 2) {
                SEC_SetCameraAnimSpeed(speed);
            }
            break;

        case 19: /* model node display */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            if (prm1 == 0) {
                B3D_ModelSetNodeDisp(D_005DF058[unit].modelID, prm3, prm2);
            } else if (waza->unk1B == 0) {
                B3D_ModelSetNodeDisp(D_005DF058[target].modelID, prm3, prm2);
            } else if (unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        B3D_ModelSetNodeDisp(D_005DF058[i].modelID, prm3, prm2);
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        B3D_ModelSetNodeDisp(D_005DF058[i].modelID, prm3, prm2);
                    }
                }
            }
            break;

        case 20: /* motion hold */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            if (prm1 == 0) {
                func_0053D890(unit, prm2);
                if (prm2 == 1) {
                    w->hold[unit] = prm2;
                } else {
                    w->hold[unit] = 0;
                }
            } else if (waza->unk1B == 0) {
                if (unit < 6) {
                    func_0053D890(target, prm2);
                    if (prm2 == 1) {
                        w->hold[target] = prm2;
                    } else {
                        w->hold[target] = 0;
                    }
                } else {
                    func_0053D890(unit, prm2);
                    if (prm2 == 1) {
                        w->hold[unit] = prm2;
                    } else {
                        w->hold[unit] = 0;
                    }
                }
            } else if (unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        func_0053D890(i, prm2);
                        if (prm2 == 1) {
                            w->hold[i] = prm2;
                        } else {
                            w->hold[i] = 0;
                        }
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        func_0053D890(i, prm2);
                        if (prm2 == 1) {
                            w->hold[i] = prm2;
                        } else {
                            w->hold[i] = 0;
                        }
                    }
                }
            }
            break;

        case 21: /* motion step */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            prm2 = *D_005E0E9C++;
            prm3 = *D_005E0E9C++;
            prm4 = *D_005E0E9C++;
            prm5 = *D_005E0E9C++;
            prm6 = *D_005E0E9C++;
            if (prm1 == 0) {
                func_0053D448(unit, prm2, prm3, prm4, prm5);
                if (prm6 == 0) {
                    w->hold[unit] = 0;
                } else {
                    w->hold[unit] = 1;
                }
            } else if (waza->unk1B == 0) {
                if (unit < 6) {
                    func_0053D448(target, prm2, prm3, prm4, prm5);
                    if (prm6 == 0) {
                        w->hold[unit] = 0;
                    } else {
                        w->hold[unit] = 1;
                    }
                } else {
                    func_0053D448(unit, prm2, prm3, prm4, prm5);
                    if (prm6 == 0) {
                        w->hold[unit] = 0;
                    } else {
                        w->hold[unit] = 1;
                    }
                }
            } else if (unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        func_0053D448(i, prm2, prm3, prm4, prm5);
                        if (prm6 == 0) {
                            w->hold[unit] = 0;
                        } else {
                            w->hold[unit] = 1;
                        }
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    if (!(D_005E1C78[i] & 1)) {
                        func_0053D448(i, prm2, prm3, prm4, prm5);
                        if (prm6 == 0) {
                            w->hold[unit] = 0;
                        } else {
                            w->hold[unit] = 1;
                        }
                    }
                }
            }
            break;

        case 22: /* wait for the motion end */
            D_005E0E9C++;
            prm1 = *D_005E0E9C++;
            if (prm1 == 0) {
                if (func_0053D788(unit, 1, 0, 0) == 0) {
                    D_005E0E9C -= 2;
                    goto wait;
                }
            } else if (waza->unk1B == 0) {
                if (unit < 6) {
                    if (func_0053D788(target, 1, 0, 0) == 0) {
                        D_005E0E9C -= 2;
                        goto wait;
                    }
                } else if (func_0053D788(unit, 1, 0, 0) == 0) {
                    D_005E0E9C -= 2;
                    goto wait;
                }
            } else if (unit < 6) {
                for (i = 6; i < 11; i++) {
                    if (!(D_005E1C78[i] & 1) && func_0053D788(i, 1, 0, 0) == 0) {
                        D_005E0E9C -= 2;
                        goto wait;
                    }
                }
            } else {
                for (i = 0; i < 6; i++) {
                    if (!(D_005E1C78[i] & 1) && func_0053D788(i, 1, 0, 0) == 0) {
                        D_005E0E9C -= 2;
                        goto wait;
                    }
                }
            }
            break;

        case 23: /* wait frames */
            D_005E0E9C++;
            D_005E0EA4 = *D_005E0E9C++;
            break;

        case 24: /* end of the script */
            done = 1;
            break;
        }
    }
wait:

    /* moves */
    for (j = 0; j < 11; j++) {
        if (w->moveUnit[j] != 0xFF) {
            entry = &D_005DF058[w->moveUnit[j]];
            body = B3D_GetModel(entry->modelID);
            shadow = B3D_GetModel(D_005DEFB8[w->moveUnit[j]]);
            move.x = w->moveStep[j].x * sesPlaySpeed;
            move.y = w->moveStep[j].y * sesPlaySpeed;
            move.z = w->moveStep[j].z * sesPlaySpeed;
            B3D_TranslateObject(body->matrix, &move, 1);
            B3D_TranslateObject(shadow->matrix, &move, 1);
            w->moveFrame[j] -= sesPlaySpeed;
            if (w->moveFrame[j] <= 0.0f) {
                w->moveUnit[j] = 0xFF;
            }
        }
    }
    /* light fades */
    if (w->modelFrame > 0.0f) {
        w->modelCol[0] += w->modelStep[0] * sesPlaySpeed;
        w->modelCol[1] += w->modelStep[1] * sesPlaySpeed;
        w->modelCol[2] += w->modelStep[2] * sesPlaySpeed;
        w->modelCol[3] += w->modelStep[3] * sesPlaySpeed;
        SEB_SetModelLightColor(w->modelCol[0], w->modelCol[1], w->modelCol[2], w->modelCol[3]);
        w->modelFrame -= sesPlaySpeed;
    }
    if (w->bgFrames > 0.0f) {
        w->bgColor[0] += w->bgStep[0] * sesPlaySpeed;
        w->bgColor[1] += w->bgStep[1] * sesPlaySpeed;
        w->bgColor[2] += w->bgStep[2] * sesPlaySpeed;
        w->bgColor[3] += w->bgStep[3] * sesPlaySpeed;
        SEB_SetBgLightColor(w->bgColor[0], w->bgColor[1], w->bgColor[2], w->bgColor[3]);
        w->bgFrames -= sesPlaySpeed;
    }
    /* motions that ended go back to the stand motion */
    for (i = 0; i < 11; i++) {
        eff = &D_005DE7D8[i];
        if (!(D_005E1C78[i] & 1)) {
            state = &D_005E0EA8[i];
            if (*state != 0) {
                if (w->hold[i] == 0) {
                    holdOn = 0;
                } else {
                    holdOn = 1;
                }
                if (func_0053D788(i, holdOn, 1, 0xFF) == 2) {
                    if (*state == 1) {
                        if (D_005E0CE0[i] == 1) {
                            if (i < 6 || func_0053D8D8(i) != 2) {
                                func_0053C930(i, 9, 1, 0xFF);
                                *state = 0;
                            } else {
                                func_0053C930(i, 2, 1, 0xFF);
                                *state = 0;
                            }
                        } else if (D_005E0CE0[i] == 2) {
                            if (i < 6 || func_0053D8D8(i) != 2) {
                                func_0053C930(i, 0xC, 1, 0xFF);
                                *state = 0;
                            } else {
                                func_0053C930(i, 2, 1, 0xFF);
                                *state = 0;
                            }
                        } else {
                            func_0053C930(i, 0, 1, 0xFF);
                            if (i == unit && (w->flags & 8)) {
                                entry = &D_005DF058[i];
                                body = B3D_GetModel(entry->modelID);
                                shadow = B3D_GetModel(D_005DEFB8[i]);
                                vp = &body->matrix->pos;
                                if (i < 6) {
                                    vp->x = D_00595148[1][2].x;
                                    vp->z = D_00595148[1][2].z;
                                } else {
                                    vp->x = D_00595148[8][1].x;
                                    vp->z = D_00595148[8][1].z;
                                }
                                B3D_MatrixUpdate((B3dMatrix *)body->matrix);
                                vp = &shadow->matrix->pos;
                                if (unit < 6) {
                                    vp->x = D_00595148[1][2].x;
                                    vp->z = D_00595148[1][2].z;
                                } else {
                                    vp->x = D_00595148[8][1].x;
                                    vp->z = D_00595148[8][1].z;
                                }
                                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                                eff->unk28 = vp->x;
                                eff->unk2C = vp->y;
                                eff->unk30 = vp->z;
                                w->flags &= ~8;
                            }
                        }
                    }
                }
            }
        }
    }
    /* end of the script: release the action node */
    if (done == 1) {
        D_005E1120[no] = D_005E111A;
        D_005E111A = no;
        if (D_005E1119 == no) {
            if (node->next != 0xFF) {
                D_005E1119 = node->next;
            } else {
                D_005E1119 = 0xFF;
            }
        } else {
            SesActionNode *prev = &D_005E1188[D_005E1119];
            for (;;) {
                if (prev->next == no) {
                    prev->next = node->next;
                    break;
                }
                prev = &D_005E1188[prev->next];
            }
        }
        D_005E1118--;
    }
}
