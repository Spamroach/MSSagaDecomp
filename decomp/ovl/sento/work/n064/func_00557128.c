#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u16 unk10; u8 unk12; u8 unk13[10]; u8 unk1D[11]; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 pad33; s32 unk34; s16 unk38; u8 pad3A[2]; s32 unk3C[11]; u8 unk68; SentoActHit hit[11]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; s32 unk828[11][12]; s32 unkA38[11][12]; } SentoActResult;
typedef struct SentoDamage { s32 hp; s32 tp; s32 charge; } SentoDamage;
extern u8 D_005EC4C0[];
extern u8 D_005EC5B8;
extern u8 D_005EC5B9;
extern u8 D_005EC5C0[2];
extern u8 D_005EC5C8[2];
extern u16 skCounterShotWeapon[];
extern u8 D_0059DE20[];
extern u8 D_0059DE80[];
extern u16 D_0059DEC8[];
extern u8 D_0059DEE0[];
extern u16 D_0059DEE8[];
extern s8 D_0059DEF0[];
extern s8 D_0059DF18[];
extern u8 D_0059DF40[];
extern u8 D_0059DF48[];
extern s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind);
extern s32 SentoNaibu_SetSentoTokushu(u8 id, s8 kind);
extern s32 SK_ChargeTypeCheck(u16 skill, u16 weapon, u8 kind);
extern void SK_WeaponTypeSet(u8 unit, u16 *weapons);
extern s32 SentoNaibu_GetHayasa(u8 id);
extern s32 SentoNaibu_ChargeZogen(u8 id, s32 delta);
extern s32 SentoNaibu_GetNowCharge(u8 id);
extern s32 SentoNaibu_GetMaxCharge(u8 id);
extern s32 SentoNaibu_SetMaxCharge(u8 id, u8 charge);
extern s32 SentoNaibu_BukiShiyoChk(u8 id, u16 bukiNo);
extern s32 SentoNaibu_SelectBukiTaishoChk(u8 id, u8 target, u16 bukiNo);
extern s32 SentoNaibu_TechShiyoChk(u8 id, u16 techNo);
extern s32 SentoNaibu_SelectTechTaishoChk(u8 userNo, u8 targetNo, u16 techNo);
extern s32 SentoNaibu_ChargeShiyoChk(u8 id, u16 chargeNo);
extern s32 SentoNaibu_SelectChargeTaishoChk(u8 id, u8 target, u16 chargeNo);
extern s32 SentoNaibu_ItemShiyoChk(u8 id, u16 itemNo);
extern s32 SentoNaibu_SelectItemTaishoChk(u8 targetNo, u16 itemNo);
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
extern s32 Naibu_SetCharJyotaiIjyo(u8 no, s8 jyotai);
extern s32 func_00562130(u16 waza);
extern s32 func_005621A0(u8 user, u8 target, u16 waza, SentoDamage *dmg, u8 flag);
extern void func_00562538(u8 user, u8 target, SentoDamage *dmg);
extern void func_00562710(u8 target, u16 waza, u32 *flags);
extern void func_00563530(u8 user, u16 waza, SentoDamage *dmg);
extern s32 func_005638E8(u8 user, u8 target, u16 waza, u8 flag);
extern s32 func_00563C90(u8 user, u8 target, u16 waza, u16 weapon);
extern s32 func_00563E08(u8 user, u8 target, u16 waza, u16 weapon, u8 swing, SentoDamage *dmg);
extern s32 func_005641F8(u8 id);
extern s32 func_00564268(u8 id);
extern s32 func_005642C8(u8 id, u16 waza);
extern s32 func_005643C0(u8 id, u16 waza);
extern s32 func_00564490(u8 id);
/* code */
/* Random number in [0, n). */
#define SENTO_RND(n) (((RND_Godo0() >> 8) * (n)) >> 24)
/* Result code of a unit for one hit (hit[unit] is a row of 12 codes). */
#define ACT_HIT(t, n) ((&act->hit[t].result)[n])
/* MS of a party member / data of an enemy. */
#define SENTO_MS(t) (&GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[t]].unk0])
#define SENTO_TEKI(t) (&GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[(t) - 6].unk0].unk2])
/* Resistance flags of an equipped part. */
#define SENTO_PART_FLAGS(no) (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[no].unk20].unk10)
/* Number of the MS's parts that resist effects of the class mask, turned into a hit chance out of 128. */
#define SENTO_RESIST_CHANCE(cnt, isFriend, t, mask)                                                \
    cnt = 0;                                                                                       \
    if (isFriend) {                                                                                \
        for (j = 0; j < 4; j++) {                                                                  \
            if (SENTO_MS(t)->unk52[6 + j] != 0xFFFF &&                                             \
                (SENTO_PART_FLAGS(SENTO_MS(t)->unk52[6 + j]) & (mask))) {                          \
                cnt++;                                                                             \
            }                                                                                      \
        }                                                                                          \
        if (SENTO_PART_FLAGS(SENTO_MS(t)->unk52[0]) & (mask)) {                                    \
            cnt++;                                                                                 \
        }                                                                                          \
        if (SENTO_PART_FLAGS(SENTO_MS(t)->unk52[5]) & (mask)) {                                    \
            cnt++;                                                                                 \
        }                                                                                          \
        if (SENTO_PART_FLAGS(SENTO_MS(t)->unk52[4]) & (mask)) {                                    \
            cnt++;                                                                                 \
        }                                                                                          \
        if (SENTO_PART_FLAGS(SENTO_MS(t)->unk52[3]) & (mask)) {                                    \
            cnt++;                                                                                 \
        }                                                                                          \
        if (SENTO_MS(t)->unk52[2] != 0xFFFF && (SENTO_PART_FLAGS(SENTO_MS(t)->unk52[2]) & (mask))) { \
            cnt++;                                                                                 \
        }                                                                                          \
        if (SENTO_MS(t)->unk52[1] != 0xFFFF && (SENTO_PART_FLAGS(SENTO_MS(t)->unk52[1]) & (mask))) { \
            cnt++;                                                                                 \
        }                                                                                          \
    } else {                                                                                       \
        cnt = 1;                                                                                   \
    }                                                                                              \
    if (cnt != 0) {                                                                                \
        cnt = 64 / cnt;                                                                            \
    }

/* Resolves one battle command (attack, technique, charge, item, guard, escape...) into an action result:
 * picks the targets, rolls hits and counters, applies damage and status changes and records them. */
void func_00557128(SentoComd *cmd, SentoActResult *act, u8 counter, u8 flag)
{
    u8 order[11];
    u8 msList[16];
    u8 charList[16];
    u8 hitCount[5];
    u16 weapons[16];
    SentoDamage dmg;
    u32 flags;
    s8 chargeNow;
    u8 i;
    u8 num;
    u8 nHit;
    u8 user;
    u8 target;
    u8 hitNo;
    s32 res;
    u8 crit;
    u8 nGuard;
    s32 applied;
    u8 escCount;
    u8 first;
    u8 last;
    u8 nSwing;
    u8 swing;
    u8 nNoHit;
    u8 nMiss;
    u8 countered;
    u8 cnt;
    u16 waza;
    u16 weapon;
    s32 hayasa;
    s32 targetHayasa;
    u32 kaijyo;
    u32 tokushu;
    u32 resist2;
    GlbRec116D8 *tech;
    GlbRec12024 *chg;
    GlbRecBC94 *item;
    u8 *hitFlag;
    u8 *cmdTargets;
    u8 *actTargets;
    s32 *unitState;
    u8 *results;
    u8 k;
    u8 nMs;
    u8 nChar;
    u8 total;
    u8 rest;
    u8 a;
    u8 b;
    u8 tmp;
    u8 e;
    u8 resistCnt;
    s8 cost;
    s32 j;
    s32 n;
    s32 start;
    s32 end;
    s32 r;
    s32 disabled;
    s32 guard;
    s32 skip;
    s32 miss;
    s32 isFriend;
    s32 sleepKind;
    u32 bit;
    u32 resist;
    u32 armor;
    GlbRecBFA8 *equip;
    u8 other;
    f32 ratio;
    f32 rate;

    if (counter == 0) {
        /* a unit under a disabling special state cannot use some command kinds */
        disabled = 0;
        if (SentoNaibu_SentoTokushuChk(cmd->unk0, 3) > 0) {
            disabled = 1;
        } else if (SentoNaibu_SentoTokushuChk(cmd->unk0, 2) > 0) {
            if (cmd->unkD == 1) {
                disabled = 1;
            } else {
                disabled = 0;
            }
            if (cmd->unkD == 3) {
                if (SK_ChargeTypeCheck(cmd->unkE, cmd->unk10, 3) == 1) {
                    disabled = 1;
                }
            }
        } else if (SentoNaibu_SentoTokushuChk(cmd->unk0, 0) > 0) {
            if (cmd->unkD == 1) {
                if (func_00562130(cmd->unkE) == 0) {
                    disabled = 1;
                } else {
                    disabled = 0;
                }
            } else if (cmd->unkD == 3) {
                if (SK_ChargeTypeCheck(cmd->unkE, cmd->unk10, 1) == 1) {
                    disabled = 1;
                } else {
                    disabled = 0;
                }
            }
        } else if (SentoNaibu_SentoTokushuChk(cmd->unk0, 1) > 0) {
            if (cmd->unkD == 1) {
                if (func_00562130(cmd->unkE) == 1) {
                    disabled = 1;
                } else {
                    disabled = 0;
                }
            } else if (cmd->unkD == 3) {
                if (SK_ChargeTypeCheck(cmd->unkE, cmd->unk10, 2) == 1) {
                    disabled = 1;
                } else {
                    disabled = 0;
                }
            }
        }
        if (disabled == 1) {
            cmd->unkD = 0;
            cmd->unk10 = 0xFFFF;
            cmd->unkE = 0xFFFF;
            if (cmd->unk0 >= 6) {
                D_005EC5B8 |= disabled << (cmd->unk0 - 6);
            }
        }
    }

    act->chara[0] = cmd->unk0;
    act->kind = cmd->unkD;
    act->waza = cmd->unkE;
    act->unk10 = cmd->unk10;
    cmd->unkE &= 0x7FFF;
    cmd->unk10 &= 0x7FFF;
    if (flag == 1) {
        act->unk68 |= 2;
    }
    hitFlag = &act->unk12;
    i = 0;
    cmdTargets = cmd->unk1;
    actTargets = &act->chara[1];
    unitState = act->unk3C;
    do {
        hitFlag[i++] = 0;
    } while (i < 11);

    /* number of targets the command was given */
    for (i = 0; i < 12 && cmdTargets[i] != 0xFF; i++) {
        if (cmdTargets[i] < 3) {
        }
    }
    num = i;
    hayasa = SentoNaibu_GetHayasa(cmd->unk0);

    /* the units that can still be targeted, in random order */
    n = 0;
    i = 0;
    do {
        order[i] = 0xFF;
        if (i < 3) {
            if (GLB_DATA->unkB89[i] != 0xFF && Naibu_MsJyotaiChk(i, 6) == 0) {
                order[n++] = i;
            } else {
                order[n++] = 0xFF;
            }
        } else if (i >= 6) {
            if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF && Naibu_MsJyotaiChk(i, 6) == 0) {
                order[n++] = i;
            } else {
                order[n++] = 0xFF;
            }
        }
        i++;
    } while (i < 11);
    k = 0;
    do {
        a = SENTO_RND(11);
        b = SENTO_RND(11);
        if (a != b) {
            target = order[a];
            order[a] = order[b];
            order[b] = target;
            k++;
        }
    } while (k < 20);

    switch (cmd->unkD) {
    case 1:
        /* weapon attack */
        waza = cmd->unkE;
        hitNo = 0;
        flags = 0;
        equip = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[waza].unk20];
        if (counter == 1 ||
            (counter == 0 && SentoNaibu_BukiShiyoChk(cmd->unk0, waza) == 0 && Naibu_MsJyotaiChk(cmd->unk0, 2) != 1)) {
            target = cmd->unk1[0];
            results = &act->hit[0].result;
            if (func_00562130(waza) == 0 && counter == 0) {
                /* a unit that covers its side takes the melee hit */
                start = 0;
                if (target < 6) {
                    end = 3;
                } else {
                    start = 6;
                    end = 11;
                }
                for (j = start; j < end; j++) {
                    if (SentoNaibu_SentoTokushuChk(j, 4) > 0 && Naibu_MsJyotaiChk(j, 6) == 0) {
                        target = j;
                        if (j >= 6) {
                            D_005EC5C0[1] = 1;
                        } else {
                            D_005EC5C0[0] = 1;
                        }
                        break;
                    }
                }
            }
            if (counter == 0 && SentoNaibu_SelectBukiTaishoChk(cmd->unk0, target, waza) == -1) {
                for (j = 0; j < 11; j++) {
                    if (order[j] != 0xFF && SentoNaibu_SelectBukiTaishoChk(cmd->unk0, order[j], waza) != -1) {
                        if (target < 6) {
                            if (order[j] < 3) {
                                target = order[j];
                                break;
                            }
                        } else if (order[j] >= 6) {
                            target = order[j];
                            break;
                        }
                    }
                }
            }
            act->chara[1] = target;
            targetHayasa = SentoNaibu_GetHayasa(target);
            if (counter == 0) {
                cost = equip->unk0;
                act->unk28 = -cost;
                act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -cost);
            } else {
                act->unk28 = 0;
                act->unk32 = SentoNaibu_GetNowCharge(cmd->unk0);
            }
            user = cmd->unk0;
            if (func_00562130(waza) == 0) {
                if (counter == 0) {
                    /* melee: a unit of the target's side with a counter attack strikes first */
                    start = 0;
                    if (target < 6) {
                        end = 3;
                    } else {
                        start = 6;
                        end = 11;
                    }
                    for (j = start; j < end; j++) {
                        if (SentoNaibu_SentoTokushuChk(j, 6) > 0 && Naibu_MsJyotaiChk(j, 4) == 0 &&
                            Naibu_MsJyotaiChk(j, 2) == 0 && Naibu_MsJyotaiChk(j, 6) == 0 &&
                            Naibu_CharJyotaiChk(j, 2) == 0 && Naibu_CharJyotaiChk(j, 1) == 0) {
                            act->unk1D[0] = j;
                            act->unk174[j][hitNo] = 0;
                            act->unk384[j][hitNo] = 0;
                            act->unkED[j][0] = 0;
                            act->hp[j][hitNo] = Naibu_GetNowHp(j);
                            act->tp[j][hitNo] = Naibu_GetNowTp(j);
                            act->unk48C[j][0] = SentoNaibu_GetNowCharge(j);
                            ACT_HIT(j, 0) = 0x1C;
                            if (func_00564268(user) == 1) {
                                guard = 1;
                            } else {
                                guard = 0;
                            }
                            if (guard == 0) {
                                if (func_005642C8(user, skCounterShotWeapon[j]) == 1) {
                                    guard = 1;
                                } else {
                                    guard = 0;
                                }
                            }
                            if (guard == 0) {
                                if (func_005643C0(user, skCounterShotWeapon[j]) == 1) {
                                    guard = 1;
                                } else {
                                    guard = 0;
                                }
                            }
                            if (guard == 0) {
                                res = func_005621A0(j, user, skCounterShotWeapon[j], &dmg, 0);
                                if (res & 2) {
                                    flags |= (Naibu_CharJyotaiChk(user, 4) == 1) ? 0x01000000 : 0x02000000;
                                }
                                act->unk2C = 0;
                                act->unk30 = 0;
                                act->unk34 = Naibu_GetNowHp(user);
                                act->unk38 = Naibu_GetNowTp(user);
                                func_00562538(j, user, &dmg);
                                act->unk174[user][hitNo] = dmg.hp;
                                act->unk384[user][hitNo] = dmg.tp;
                                act->unkED[user][0] = dmg.charge;
                                act->unk12++;
                                ACT_HIT(user, 0) = (res & 1) ? 0xE : 0xD;
                                bit = 1;
                                nChar = 0;
                                nMs = 0;
                                func_00562710(user, skCounterShotWeapon[j], &flags);
                                k = 0;
                                do {
                                    if (flags & bit) {
                                        if (k < 21) {
                                            if (Naibu_SetMsJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                                msList[nMs++] = k;
                                                act->unk828[user][hitNo] |= bit;
                                            }
                                        } else if (Naibu_SetCharJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                            charList[nChar++] = k;
                                            act->unk828[user][hitNo] |= bit;
                                        }
                                    }
                                    k++;
                                    bit <<= 1;
                                } while (k < 32);
                            } else {
                                dmg.hp = 0;
                                act->unk174[user][hitNo] = 0;
                                dmg.tp = 0;
                                act->unk384[user][hitNo] = 0;
                                dmg.charge = 0;
                                act->unkED[user][0] = 0;
                                *hitFlag += 1;
                                ACT_HIT(user, 0) = 0x14;
                            }
                            act->tp[user][hitNo] = Naibu_TpZogen(user, dmg.tp);
                            act->unk48C[user][0] = act->unk32;
                            if ((act->hp[user][hitNo] = Naibu_HpZogen(user, dmg.hp)) <= 0) {
                                ACT_HIT(user, 0) = (res & 1) ? 0x13 : 0x12;
                            }
                            hitNo = 1;
                            break;
                        }
                    }
                } else {
                    /* a counter attack can itself be countered */
                    start = 0;
                    if (target < 6) {
                        end = 3;
                    } else {
                        start = 6;
                        end = 11;
                    }
                    for (j = start; j < end; j++) {
                        if (SentoNaibu_SentoTokushuChk(j, 5) > 0 && Naibu_MsJyotaiChk(j, 4) == 0 &&
                            Naibu_MsJyotaiChk(j, 2) == 0 && Naibu_MsJyotaiChk(j, 6) == 0 &&
                            Naibu_CharJyotaiChk(j, 2) == 0 && Naibu_CharJyotaiChk(j, 1) == 0) {
                            act->unk1D[0] = j;
                            act->unk174[j][hitNo] = 0;
                            act->unk384[j][hitNo] = 0;
                            act->unkED[j][0] = 0;
                            act->hp[j][hitNo] = Naibu_GetNowHp(j);
                            act->tp[j][hitNo] = Naibu_GetNowTp(j);
                            act->unk48C[j][0] = SentoNaibu_GetNowCharge(j);
                            ACT_HIT(j, 0) = 0x1B;
                            if (func_00564268(user) == 1) {
                                guard = 1;
                            } else {
                                guard = 0;
                            }
                            if (guard == 0) {
                                if (func_005642C8(user, skCounterShotWeapon[j]) == 1) {
                                    guard = 1;
                                } else {
                                    guard = 0;
                                }
                            }
                            if (guard == 0) {
                                if (func_005643C0(user, skCounterShotWeapon[j]) == 1) {
                                    guard = 1;
                                } else {
                                    guard = 0;
                                }
                            }
                            if (guard == 0) {
                                res = func_005621A0(j, user, skCounterShotWeapon[j], &dmg, 0);
                                if (res & 2) {
                                    flags |= (Naibu_CharJyotaiChk(user, 4) == 1) ? 0x01000000 : 0x02000000;
                                }
                                act->unk2C = 0;
                                act->unk30 = 0;
                                act->unk34 = Naibu_GetNowHp(user);
                                act->unk38 = Naibu_GetNowTp(user);
                                func_00562538(j, user, &dmg);
                                act->unk174[user][hitNo] = dmg.hp;
                                act->unk384[user][hitNo] = dmg.tp;
                                act->unkED[user][0] = dmg.charge;
                                act->unk12++;
                                ACT_HIT(user, 0) = (res & 1) ? 0xE : 0xD;
                                bit = 1;
                                nChar = 0;
                                nMs = 0;
                                func_00562710(user, skCounterShotWeapon[j], &flags);
                                k = 0;
                                do {
                                    if (flags & bit) {
                                        if (k < 21) {
                                            if (Naibu_SetMsJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                                msList[nMs++] = k;
                                                act->unk828[user][hitNo] |= bit;
                                            }
                                        } else if (Naibu_SetCharJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                            charList[nChar++] = k;
                                            act->unk828[user][hitNo] |= bit;
                                        }
                                    }
                                    k++;
                                    bit <<= 1;
                                } while (k < 32);
                            } else {
                                dmg.hp = 0;
                                act->unk174[user][hitNo] = 0;
                                dmg.tp = 0;
                                act->unk384[user][hitNo] = 0;
                                dmg.charge = 0;
                                act->unkED[user][0] = 0;
                                *hitFlag += 1;
                                ACT_HIT(user, 0) = 0x14;
                            }
                            act->tp[user][hitNo] = Naibu_TpZogen(user, dmg.tp);
                            act->unk48C[user][0] = SentoNaibu_ChargeZogen(user, dmg.charge);
                            if ((act->hp[user][hitNo] = Naibu_HpZogen(user, dmg.hp)) <= 0) {
                                ACT_HIT(user, 0) = (res & 1) ? 0x13 : 0x12;
                            }
                            hitNo = 1;
                            break;
                        }
                    }
                }
            } else {
                /* shooting: a unit of the target's side with a counter shot fires back */
                start = 0;
                if (target < 6) {
                    end = 3;
                } else {
                    start = 6;
                    end = 11;
                }
                for (j = start; j < end; j++) {
                    if (SentoNaibu_SentoTokushuChk(j, 7) > 0 && Naibu_MsJyotaiChk(j, 4) == 0 &&
                        Naibu_MsJyotaiChk(j, 2) == 0 && Naibu_MsJyotaiChk(j, 6) == 0 &&
                        Naibu_CharJyotaiChk(j, 2) == 0 && Naibu_CharJyotaiChk(j, 1) == 0) {
                        act->unk1D[0] = j;
                        act->unk174[j][hitNo] = 0;
                        act->unk384[j][hitNo] = 0;
                        act->unkED[j][0] = 0;
                        act->hp[j][hitNo] = Naibu_GetNowHp(j);
                        act->tp[j][hitNo] = Naibu_GetNowTp(j);
                        act->unk48C[j][0] = SentoNaibu_GetNowCharge(j);
                        ACT_HIT(j, 0) = 0x1D;
                        if (func_00564268(user) == 1) {
                            guard = 1;
                        } else {
                            guard = 0;
                        }
                        if (guard == 0) {
                            if (func_005642C8(user, skCounterShotWeapon[j]) == 1) {
                                guard = 1;
                            } else {
                                guard = 0;
                            }
                        }
                        if (guard == 0) {
                            if (func_005643C0(user, skCounterShotWeapon[j]) == 1) {
                                guard = 1;
                            } else {
                                guard = 0;
                            }
                        }
                        if (guard == 0) {
                            res = func_005621A0(j, user, skCounterShotWeapon[j], &dmg, 0);
                            if (res & 2) {
                                flags |= (Naibu_CharJyotaiChk(user, 4) == 1) ? 0x01000000 : 0x02000000;
                            }
                            act->unk2C = 0;
                            act->unk30 = 0;
                            act->unk34 = Naibu_GetNowHp(user);
                            act->unk38 = Naibu_GetNowTp(user);
                            func_00562538(j, user, &dmg);
                            act->unk174[user][hitNo] = dmg.hp;
                            act->unk384[user][hitNo] = dmg.tp;
                            act->unkED[user][0] = dmg.charge;
                            act->unk12++;
                            ACT_HIT(user, 0) = (res & 1) ? 0xE : 0xD;
                            bit = 1;
                            nChar = 0;
                            nMs = 0;
                            func_00562710(user, skCounterShotWeapon[j], &flags);
                            k = 0;
                            do {
                                if (flags & bit) {
                                    if (k < 21) {
                                        if (Naibu_SetMsJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                            msList[nMs++] = k;
                                            act->unk828[user][hitNo] |= bit;
                                        }
                                    } else if (Naibu_SetCharJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                        charList[nChar++] = k;
                                        act->unk828[user][hitNo] |= bit;
                                    }
                                }
                                k++;
                                bit <<= 1;
                            } while (k < 32);
                        } else {
                            dmg.hp = 0;
                            act->unk174[user][hitNo] = 0;
                            dmg.tp = 0;
                            act->unk384[user][hitNo] = 0;
                            dmg.charge = 0;
                            act->unkED[user][0] = 0;
                            *hitFlag += 1;
                            ACT_HIT(user, 0) = 0x14;
                        }
                        act->tp[user][hitNo] = Naibu_TpZogen(user, dmg.tp);
                        act->unk48C[user][0] = SentoNaibu_ChargeZogen(user, dmg.charge);
                        if ((act->hp[user][hitNo] = Naibu_HpZogen(user, dmg.hp)) <= 0) {
                            ACT_HIT(user, 0) = (res & 1) ? 0x13 : 0x12;
                        }
                        hitNo = 1;
                        break;
                    }
                }
            }
            if (ACT_HIT(user, 0) == 0xFF && ACT_HIT(target, 0) == 0xFF) {
                /* nobody countered: the attack itself */
                guard = 0;
                act->unk12 = 1;
                if (Naibu_MsJyotaiChk(target, 4) == 1 || Naibu_CharJyotaiChk(target, 2) == 1 || user == target) {
                    guard = 1;
                }
                if (SENTO_RND(100) < GLB_DATA->unkBFA8[GLB_DATA->unk22FC[waza].unk20].unk4 || guard == 1) {
                    if (guard != 0) {
                        miss = 0;
                    } else {
                        miss = (targetHayasa / hayasa) * 10 - 10;
                        if (miss < 0) {
                            miss = 0;
                        }
                        if (miss > 50) {
                            miss = 50;
                        }
                    }
                    if (SENTO_RND(100) >= miss) {
                        guard = 0;
                        if (counter == 0) {
                            if (func_00562130(waza) == 0) {
                                guard = func_005641F8(target) == 1;
                            } else {
                                if (func_00564268(target) == 1) {
                                    guard = 1;
                                } else {
                                    guard = 0;
                                }
                                if (guard == 0) {
                                    if (func_005642C8(target, waza) == 1) {
                                        guard = 1;
                                    } else {
                                        guard = 0;
                                    }
                                    if (guard == 0) {
                                        if (func_005643C0(target, waza) == 1) {
                                            guard = 1;
                                        } else {
                                            guard = 0;
                                        }
                                    }
                                }
                            }
                        } else if (SentoNaibu_SentoTokushuChk(target, 8) > 0 || func_005641F8(target) == 1) {
                            guard = 1;
                        }
                        if (guard == 0) {
                            res = func_005621A0(cmd->unk0, target, waza, &dmg, 0);
                            if (res & 2) {
                                flags |= (Naibu_CharJyotaiChk(target, 4) == 1) ? 0x01000000 : 0x02000000;
                            }
                            func_00562538(cmd->unk0, target, &dmg);
                            if (func_00562130(waza) == 0 && SentoNaibu_SentoTokushuChk(target, 4) > 0) {
                                /* the covering unit takes half */
                                dmg.hp /= 2;
                                dmg.tp /= 2;
                                dmg.charge /= 2;
                            }
                            act->unk174[target][hitNo] = dmg.hp;
                            act->unk384[target][hitNo] = dmg.tp;
                            act->unkED[target][hitNo] = dmg.charge;
                            if (dmg.hp < 0) {
                                if (res & 1) {
                                    results[target * 12 + hitNo] = 0xE;
                                } else {
                                    results[target * 12 + hitNo] = 0xD;
                                }
                            }
                        } else {
                            dmg.hp = 0;
                            act->unk174[target][hitNo] = 0;
                            act->unk384[target][hitNo] = 0;
                            act->unkED[target][hitNo] = 0;
                            dmg.tp = 0;
                            dmg.charge = 0;
                            results[target * 12 + hitNo] = 0x14;
                        }
                        act->tp[target][hitNo] = Naibu_TpZogen(target, dmg.tp);
                        act->unk48C[target][hitNo] = SentoNaibu_ChargeZogen(target, dmg.charge);
                        act->hp[target][hitNo] = Naibu_HpZogen(target, dmg.hp);
                        if (guard == 0) {
                            if (act->hp[target][hitNo] > 0) {
                                bit = 1;
                                nChar = 0;
                                nMs = 0;
                                func_00562710(target, waza, &flags);
                                k = 0;
                                do {
                                    if (flags & bit) {
                                        if (k < 21) {
                                            if (Naibu_SetMsJyotaiIjyo(target, D_0059DEF0[k]) == 1) {
                                                msList[nMs++] = k;
                                                act->unk828[target][hitNo] |= bit;
                                            }
                                        } else if (Naibu_SetCharJyotaiIjyo(target, D_0059DEF0[k]) == 1) {
                                            charList[nChar++] = k;
                                            act->unk828[target][hitNo] |= bit;
                                        }
                                    }
                                    k++;
                                    bit <<= 1;
                                } while (k < 32);
                            } else if (res & 1) {
                                results[target * 12 + hitNo] = 0x13;
                            } else {
                                results[target * 12 + hitNo] = 0x12;
                            }
                        }
                    } else {
                        /* dodged */
                        results[target * 12 + hitNo] = 0xF;
                        act->unk174[target][hitNo] = 10000;
                        act->unk384[target][hitNo] = 0;
                        act->unkED[target][hitNo] = 0;
                        act->hp[target][hitNo] = Naibu_GetNowHp(target);
                        act->tp[target][hitNo] = Naibu_GetNowTp(target);
                        act->unk48C[target][hitNo] = SentoNaibu_GetNowCharge(target);
                    }
                } else {
                    /* missed */
                    results[target * 12 + hitNo] = 0xC;
                    act->unk174[target][hitNo] = 10000;
                    act->unk384[target][hitNo] = 0;
                    act->unkED[target][hitNo] = 0;
                    act->hp[target][hitNo] = Naibu_GetNowHp(target);
                    act->tp[target][hitNo] = Naibu_GetNowTp(target);
                    act->unk48C[target][hitNo] = SentoNaibu_GetNowCharge(target);
                }
            }
        } else {
            /* the weapon cannot be used */
            user = cmd->unk0;
            act->chara[1] = user;
            ACT_HIT(user, 0) = 0x1F;
            cost = equip->unk0;
            act->unk28 = -cost;
            act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -cost);
            act->unk174[user][0] = 10000;
            act->unk384[user][0] = 0;
            act->unkED[user][0] = 0;
            act->hp[user][0] = Naibu_GetNowHp(user);
            act->tp[user][0] = Naibu_GetNowTp(user);
            act->unk48C[user][0] = SentoNaibu_GetNowCharge(user);
            if (Naibu_MsJyotaiChk(user, 4) == 1 || Naibu_CharJyotaiChk(user, 2) == 1) {
                act->unk68 |= 1;
            } else if (Naibu_MsJyotaiChk(user, 2) == 1) {
                act->unk68 |= 8;
            }
        }
        break;

    case 2:
        /* technique */
        waza = cmd->unkE;
        tech = &GLB_DATA->unk116D8[waza];
        if (SentoNaibu_TechShiyoChk(cmd->unk0, waza) == 0 && Naibu_CharJyotaiChk(cmd->unk0, 0) == 0) {
            if (tech->unk1A == 1) {
                switch (waza) {
                case 41:
                    total = 12;
                    break;
                case 42:
                    total = 9;
                    break;
                case 40:
                case 43:
                case 66:
                    total = 6;
                    break;
                }
            }
            i = 0;
            switch (tech->unk1B) {
            case 1:
            case 4:
            case 6:
            case 10:
                if (cmd->unk1[0] < 6) {
                    for (j = 0; j < 3; j++) {
                        if (SentoNaibu_SelectTechTaishoChk(cmd->unk0, j, waza) == 0) {
                            cmdTargets[i++] = j;
                        }
                    }
                } else {
                    for (j = 6; j < 11; j++) {
                        if (SentoNaibu_SelectTechTaishoChk(cmd->unk0, j, waza) == 0) {
                            cmdTargets[i++] = j;
                        }
                    }
                }
                cmdTargets[i] = 0xFF;
                break;
            case 5:
                for (j = 0; j < 11; j++) {
                    if ((u32)(j - 3) >= 3 && SentoNaibu_SelectTechTaishoChk(cmd->unk0, j, waza) == 0) {
                        cmdTargets[i++] = j;
                    }
                }
                cmdTargets[i] = 0xFF;
                break;
            }
            if (i != 0) {
                num = i;
            }
            chargeNow = -1;
            nHit = 0;
            if (tech->unk1A == 1) {
                /* spread the hits of a multi-hit technique over the targets */
                for (j = 4; j >= 0; j--) {
                    hitCount[j] = 0;
                }
                i = 0;
                if (num != 0) {
                    do {
                        if (i + 1 == num) {
                            cnt = total;
                        } else {
                            rest = num - 1 - i;
                            cnt = SENTO_RND(total) + 1;
                            if (total - cnt < rest) {
                                cnt = SENTO_RND(total - rest) + 1;
                            }
                            total -= cnt;
                        }
                        hitCount[i++] = cnt;
                    } while (i < num);
                }
                if (num >= 2) {
                    k = 0;
                    do {
                        a = SENTO_RND(num);
                        b = SENTO_RND(num);
                        if (a != b) {
                            tmp = hitCount[a];
                            hitCount[a] = hitCount[b];
                            hitCount[b] = tmp;
                            k++;
                        }
                    } while (k < 20);
                }
            }
            if (cmd->unk0 >= 6 && GLB_DATA->unk12FB0[GLB_DATA->unk12F60[cmd->unk0 - 6].unk0].unk10 == 0 &&
                cmd->unkD == 2 && ((u32)(waza - 0x26) < 2 || waza == 0x43 || waza == 0x44 || waza == 0x45)) {
                cmd->unk1[0] = cmd->unk0;
            }
            for (i = 0; i < num; i++) {
                hitFlag[i] = 1;
                target = cmdTargets[i];
                if (tech->unk1A == 1) {
                    cnt = hitCount[i];
                }
                for (hitNo = 0; hitNo < 1; hitNo++) {
                    dmg.charge = 0;
                    dmg.tp = 0;
                    applied = 0;
                    dmg.hp = 0;
                    if (SentoNaibu_SelectTechTaishoChk(cmd->unk0, target, waza) == -1 ||
                        Naibu_MsJyotaiChk(target, 6) == 1) {
                        /* the target is gone: look for another one */
                        if (tech->unk1B == 0 || tech->unk1B == 3) {
                            switch (tech->unk1A) {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                            case 5:
                            case 14:
                                if (waza == 0x39) {
                                    other = 11;
                                    for (j = 0; j < 11; j++) {
                                        if (order[j] != 0xFF &&
                                            SentoNaibu_SelectTechTaishoChk(cmd->unk0, order[j], waza) != -1 &&
                                            order[j] >= 6) {
                                            other = order[j];
                                            if (GLB_DATA->unk12F60[target - 6].unk0 == GLB_DATA->unk12F60[other - 6].unk0) {
                                                break;
                                            }
                                        }
                                    }
                                    if (other != 11) {
                                        target = other;
                                    }
                                } else {
                                    for (j = 0; j < 11; j++) {
                                        if (order[j] != 0xFF &&
                                            SentoNaibu_SelectTechTaishoChk(cmd->unk0, order[j], waza) != -1) {
                                            if (target < 6) {
                                                if (order[j] < 3) {
                                                    target = order[j];
                                                    break;
                                                }
                                            } else if (order[j] >= 6) {
                                                target = order[j];
                                                break;
                                            }
                                        }
                                    }
                                }
                                break;
                            case 4:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                            case 10:
                            case 11:
                            case 12:
                                if (Naibu_MsJyotaiChk(target, 6) == 1) {
                                    for (j = 0; j < 3; j++) {
                                        if (tech->unk1C[j] == 0x27) {
                                            break;
                                        }
                                    }
                                    if (j >= 3) {
                                        target = cmd->unk0;
                                    }
                                } else {
                                    target = cmd->unk0;
                                }
                                break;
                            }
                        } else if (waza != 0x3A) {
                            continue;
                        }
                    }
                    actTargets[nHit++] = target;
                    SentoNaibu_GetHayasa(target);
                    r = func_005638E8(cmd->unk0, target, waza, 0);
                    if (r == 1) {
                        flags = 0;
                        tokushu = 0;
                        kaijyo = 0;
                        skip = 0;
                        if (tech->unk1A == 14) {
                            if (tech->unk1C[0] == 0x42) {
                                ACT_HIT(target, 0) = 8;
                            } else if (tech->unk1C[0] == 0x41) {
                                GLB_DATA->unk22463[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[target - 6].unk0].unk2] = r;
                            }
                        } else {
                            if ((u8)(tech->unk1A - 7) < 2) {
                                /* healing */
                                if ((u32)(waza - 0x12) < 4 || waza == 0x34 || waza == 0x40 ||
                                    (((u16)(waza - 0x16) < 2 || waza == 0x41) && Naibu_MsJyotaiChk(target, 6) == r)) {
                                    dmg.hp = ComonNaibu_GetTechKaihukuryo(cmd->unk0, target, waza);
                                    if (((u16)(waza - 0x16) < 2 || waza == 0x41) && Naibu_MsJyotaiChk(target, 6) == 1) {
                                        /* revived: the side's lasting effects come back */
                                        if (target < 6) {
                                            if (D_005EC5C8[0] != 0) {
                                                tokushu = (D_005EC5C8[0] & 1) << 9;
                                                if (D_005EC5C8[0] & 2) {
                                                    tokushu |= 0x01000000;
                                                }
                                                if (D_005EC5C8[0] & 4) {
                                                    tokushu |= 0x400;
                                                }
                                            }
                                        } else if (D_005EC5C8[1] != 0) {
                                            tokushu = (D_005EC5C8[1] & 1) << 9;
                                            if (D_005EC5C8[1] & 2) {
                                                tokushu |= 0x01000000;
                                            }
                                            if (D_005EC5C8[1] & 4) {
                                                tokushu |= 0x400;
                                            }
                                        }
                                    }
                                } else if ((u32)(waza - 0x26) < 2 || waza == 0x43 || waza == 0x44 || waza == 0x45) {
                                    switch (waza) {
                                    case 0x26:
                                        dmg.charge = 3;
                                        break;
                                    case 0x27:
                                        dmg.charge = SentoNaibu_GetMaxCharge(target);
                                        break;
                                    case 0x43:
                                        dmg.charge = 30;
                                        break;
                                    case 0x44:
                                        dmg.charge = 50;
                                        break;
                                    case 0x45:
                                        dmg.charge = 99;
                                        break;
                                    }
                                    if (target >= 6) {
                                        D_005EC5B9 |= 1 << (target - 6);
                                    }
                                }
                            } else if (tech->unk1A == 0 || tech->unk1A == 2) {
                                func_00563530(cmd->unk0, waza, &dmg);
                                applied = 1;
                                func_00562538(cmd->unk0, target, &dmg);
                                if (tech->unk1A == 2 && func_005638E8(cmd->unk0, target, waza, 1) == 0) {
                                    skip = applied;
                                }
                            } else if (tech->unk1A == 1) {
                                for (k = 0; k < cnt; k++) {
                                    func_00563530(cmd->unk0, waza, &dmg);
                                }
                                if (cmd->unk0 < 6) {
                                    armor = SENTO_MS(cmd->unk0)->unk74;
                                } else {
                                    armor = SENTO_TEKI(cmd->unk0)->unk5C;
                                }
                                switch (waza) {
                                case 41:
                                    if (armor & 0x4000) {
                                        dmg.hp += dmg.hp * 15 / 100;
                                    } else if (armor & 0x8000) {
                                        dmg.hp += dmg.hp * 30 / 100;
                                    }
                                    break;
                                case 42:
                                    if (armor & 0x10000) {
                                        dmg.hp += dmg.hp * 15 / 100;
                                    } else if (armor & 0x20000) {
                                        dmg.hp += dmg.hp * 30 / 100;
                                    }
                                    break;
                                case 43:
                                    if (armor & 0x40000) {
                                        dmg.hp += dmg.hp * 30 / 100;
                                    }
                                    break;
                                }
                                applied = 1;
                                func_00562538(cmd->unk0, target, &dmg);
                            }
                            isFriend = target < 6;
                            if (isFriend) {
                                resist = SENTO_MS(target)->unk74;
                                resist2 = SENTO_MS(target)->unk78;
                            } else {
                                resist = SENTO_TEKI(target)->unk5C;
                                resist2 = SENTO_TEKI(target)->unk60;
                            }
                            if (skip == 0) {
                                for (k = 0; k < 3 && tech->unk1C[k] != 0xFF; k++) {
                                    e = tech->unk1C[k];
                                    if (SENTO_RND(100) >= D_0059DE80[e]) {
                                        continue;
                                    }
                                    switch (e) {
                                    case 0x0:
                                        flags |= 0x80;
                                        break;
                                    case 0x1:
                                        flags |= 0x100;
                                        break;
                                    case 0x2:
                                        flags |= 0x200;
                                        break;
                                    case 0x3:
                                        flags |= 0x400;
                                        break;
                                    case 0x4:
                                        flags |= 0x800;
                                        break;
                                    case 0x5:
                                        flags |= 0x1000;
                                        break;
                                    case 0x6:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            flags |= 0x2000;
                                        }
                                        break;
                                    case 0x7:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            flags |= 0x4000;
                                        }
                                        break;
                                    case 0x8:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            flags |= 0x8000;
                                        }
                                        break;
                                    case 0x9:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            flags |= 0x10000;
                                        }
                                        break;
                                    case 0xA:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            flags |= 0x20000;
                                        }
                                        break;
                                    case 0xB:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            flags |= 0x40000;
                                        }
                                        break;
                                    case 0xC:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            if (resist & 1) {
                                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 1);
                                                if ((RND_Godo0() >> 25) < resistCnt) {
                                                    flags |= 1;
                                                }
                                            } else {
                                                flags |= 1;
                                            }
                                        }
                                        break;
                                    case 0xD:
                                    case 0xE:
                                    case 0xF:
                                    case 0x10:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            if (resist & 4) {
                                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 4);
                                                if ((RND_Godo0() >> 25) < resistCnt) {
                                                    flags |= 2;
                                                }
                                            } else {
                                                flags |= 2;
                                            }
                                        }
                                        break;
                                    case 0x11:
                                    case 0x12:
                                    case 0x13:
                                    case 0x14:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            if (resist & 0x10) {
                                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x10);
                                                if ((RND_Godo0() >> 25) < resistCnt) {
                                                    flags |= 4;
                                                }
                                            } else {
                                                flags |= 4;
                                            }
                                        }
                                        break;
                                    case 0x15:
                                    case 0x16:
                                    case 0x17:
                                    case 0x18:
                                    case 0x19:
                                    case 0x1A:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            if (resist & 0x40) {
                                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x40);
                                                if ((RND_Godo0() >> 25) >= resistCnt) {
                                                    break;
                                                }
                                            }
                                            if ((u8)(tech->unk1C[k] - 0x15) < 2) {
                                                flags |= 0x200000;
                                            } else if (tech->unk1C[k] == 0x17) {
                                                flags |= 0x400000;
                                            } else {
                                                flags |= 0x800000;
                                            }
                                        }
                                        break;
                                    case 0x1B:
                                    case 0x1C:
                                        if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                            if (resist & 0x100) {
                                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x100);
                                                if ((RND_Godo0() >> 25) >= resistCnt) {
                                                    break;
                                                }
                                            }
                                            flags |= (Naibu_CharJyotaiChk(target, 4) == 1) ? 0x01000000 : 0x02000000;
                                        }
                                        break;
                                    case 0x1D:
                                        flags |= 0x08000000;
                                        break;
                                    case 0x1E:
                                        flags |= 0x10000000;
                                        break;
                                    case 0x1F:
                                        flags |= 0x04000000;
                                        break;
                                    case 0x20:
                                        flags |= 8;
                                        break;
                                    case 0x21:
                                        flags |= 0x10;
                                        break;
                                    case 0x22:
                                        flags |= 0x20;
                                        break;
                                    case 0x23:
                                        flags |= 0x20000000;
                                        break;
                                    case 0x24:
                                        kaijyo |= 1;
                                        break;
                                    case 0x25:
                                        kaijyo |= 2;
                                        break;
                                    case 0x26:
                                        kaijyo |= 4;
                                        break;
                                    case 0x27:
                                        kaijyo |= 0x40;
                                        break;
                                    case 0x28:
                                        kaijyo |= 0x100000;
                                        break;
                                    case 0x29:
                                        kaijyo |= 0x200000;
                                        break;
                                    case 0x2A:
                                        kaijyo |= 0x400000;
                                        break;
                                    case 0x2B:
                                        kaijyo |= 0x800000;
                                        break;
                                    case 0x2C:
                                        if (Naibu_CharJyotaiChk(target, 5) == 1) {
                                            kaijyo |= 0x01000000;
                                        } else {
                                            kaijyo |= 0x02000000;
                                        }
                                        break;
                                    case 0x2D:
                                        kaijyo |= 0x40000000;
                                        break;
                                    case 0x2E:
                                        kaijyo |= 0x03E00000;
                                        break;
                                    case 0x2F:
                                        kaijyo |= 0x20001FB8;
                                        break;
                                    case 0x30:
                                        tokushu |= 1;
                                        break;
                                    case 0x31:
                                        tokushu |= 2;
                                        break;
                                    case 0x32:
                                        tokushu |= 4;
                                        break;
                                    case 0x33:
                                        tokushu |= 8;
                                        break;
                                    case 0x34:
                                        tokushu |= 0x10;
                                        break;
                                    case 0x35:
                                        tokushu |= 0x20;
                                        break;
                                    case 0x36:
                                        tokushu |= 0x40;
                                        break;
                                    case 0x37:
                                        tokushu |= 0x01000000;
                                        if (cmd->unk0 < 6) {
                                            D_005EC5C8[0] |= 2;
                                        } else {
                                            D_005EC5C8[1] |= 2;
                                        }
                                        break;
                                    case 0x38:
                                        tokushu |= 0x100;
                                        break;
                                    case 0x39:
                                        tokushu |= 0x200;
                                        if (cmd->unk0 < 6) {
                                            D_005EC5C8[0] |= 1;
                                        } else {
                                            D_005EC5C8[1] |= 1;
                                        }
                                        break;
                                    case 0x3A:
                                        tokushu |= 0x400;
                                        if (cmd->unk0 < 6) {
                                            D_005EC5C8[0] |= 4;
                                        } else {
                                            D_005EC5C8[1] |= 4;
                                        }
                                        break;
                                    case 0x3B:
                                        tokushu |= 0x800;
                                        break;
                                    case 0x3C:
                                        tokushu |= 0x1000;
                                        break;
                                    case 0x3D:
                                        tokushu |= 0x2000;
                                        break;
                                    case 0x3E:
                                        tokushu |= 0x4000;
                                        break;
                                    case 0x3F:
                                        tokushu |= 0x8000;
                                        break;
                                    case 0x40:
                                        tokushu |= 0x10000;
                                        break;
                                    case 0x41:
                                        tokushu |= 0x20000;
                                        break;
                                    case 0x42:
                                        tokushu |= 0x40000;
                                        break;
                                    }
                                }
                            } else {
                                flags = 0;
                                tokushu = 0;
                                kaijyo = 0;
                            }
                        }
                        if ((resist2 & 0x2000) && dmg.hp < 0) {
                            dmg.hp = 0;
                        }
                        act->unk174[target][hitNo] = dmg.hp;
                        act->unk384[target][hitNo] = dmg.tp;
                        act->unkED[target][hitNo] = dmg.charge;
                        act->tp[target][hitNo] = Naibu_TpZogen(target, dmg.tp);
                        if (dmg.charge >= 11) {
                            SentoNaibu_SetMaxCharge(target, dmg.charge);
                        }
                        if (cmd->unk0 == target) {
                            chargeNow = SentoNaibu_GetNowCharge(target);
                            if (dmg.charge <= 0) {
                                act->unk48C[target][hitNo] =
                                    SentoNaibu_ChargeZogen(target, (s8)(chargeNow + dmg.charge - 1) - chargeNow);
                            } else {
                                act->unk48C[target][hitNo] = SentoNaibu_ChargeZogen(target, dmg.charge);
                                chargeNow = dmg.charge + 1;
                            }
                        } else {
                            act->unk48C[target][hitNo] = SentoNaibu_ChargeZogen(target, dmg.charge);
                        }
                        act->hp[target][hitNo] = Naibu_HpZogen(target, dmg.hp);
                        if (act->hp[target][hitNo] > 0) {
                            sleepKind = (u32)(waza - 0x1B) < 3;
                            bit = 1;
                            nChar = 0;
                            nMs = 0;
                            k = 0;
                            do {
                                if (flags & bit) {
                                    if (k < 21) {
                                        r = Naibu_SetMsJyotaiIjyo(target, D_0059DEF0[k]);
                                        if (r == 1) {
                                            msList[nMs++] = k;
                                            act->unk828[target][hitNo] |= bit;
                                            if (sleepKind && act->unk174[target][hitNo] != 0) {
                                                act->unk174[target][hitNo] = 0;
                                            }
                                        } else if (r == 2) {
                                            if (k < 7) {
                                                if (dmg.hp == 0) {
                                                    act->unk174[target][hitNo] = 15000;
                                                }
                                            } else {
                                                act->unk174[target][hitNo] = 20000;
                                            }
                                            if (sleepKind && (act->unkA38[target][hitNo] & 0x38)) {
                                                act->unk174[target][hitNo] = 0;
                                            }
                                        } else if (r == 3) {
                                            if (applied == 0) {
                                                if (k == 7 || k == 9 || k == 11 || k == 13 || k == 15 || k == 17) {
                                                    if (Naibu_MsJyotaiChk(target, D_0059DEF0[k + 1]) == 1) {
                                                        act->unk174[target][hitNo] = 20000;
                                                    } else {
                                                        act->unk174[target][hitNo] = 25000;
                                                    }
                                                } else {
                                                    act->unk174[target][hitNo] = 25000;
                                                }
                                            }
                                            if (sleepKind && (act->unkA38[target][hitNo] & 0x38)) {
                                                act->unk174[target][hitNo] = 0;
                                            }
                                        }
                                    } else {
                                        r = Naibu_SetCharJyotaiIjyo(target, D_0059DEF0[k]);
                                        if (r == 1) {
                                            charList[nChar++] = k;
                                            act->unk828[target][hitNo] |= bit;
                                        } else if (r == 2) {
                                            act->unk174[target][hitNo] = 20000;
                                        } else if (r == 3 && applied == 0) {
                                            act->unk174[target][hitNo] = 25000;
                                        }
                                    }
                                }
                                if (kaijyo & bit) {
                                    if (k < 21) {
                                        if (Naibu_SetMsJyotaiKaijyo(target, D_0059DF18[k]) == 1) {
                                            msList[nMs++] = k | 0x80;
                                            act->unkA38[target][hitNo] |= bit;
                                            if (sleepKind && act->unk174[target][hitNo] != 0) {
                                                act->unk174[target][hitNo] = 0;
                                            }
                                        } else if (sleepKind && (act->unk828[target][hitNo] & 0x38)) {
                                            act->unk174[target][hitNo] = 0;
                                        } else {
                                            act->unk174[target][hitNo] = 10000;
                                        }
                                    } else if (Naibu_SetCharJyotaiKaijyo(target, D_0059DF18[k]) == 1) {
                                        charList[nChar++] = k | 0x80;
                                        act->unkA38[target][hitNo] |= bit;
                                    } else if (waza == 0x32 && (act->unk828[target][hitNo] & 0x20000000)) {
                                        act->unk174[target][hitNo] = 0;
                                    } else if (act->unk174[target][hitNo] == 0) {
                                        act->unk174[target][hitNo] = 10000;
                                    }
                                }
                                k++;
                                bit <<= 1;
                            } while (k < 32);
                            if (act->unk174[target][hitNo] == 10000 &&
                                (act->unk828[target][hitNo] != 0 || act->unkA38[target][hitNo] != 0)) {
                                act->unk174[target][hitNo] = 0;
                            }
                            bit = 1;
                            k = 0;
                            do {
                                if (tokushu & bit) {
                                    SentoNaibu_SetSentoTokushu(target, k);
                                }
                                k++;
                                bit <<= 1;
                            } while (k < 25);
                            switch (tech->unk1A) {
                            case 0:
                            case 1:
                            case 2:
                                if (dmg.hp < 0) {
                                    ACT_HIT(target, hitNo) = 0x15;
                                }
                                break;
                            case 3:
                            case 5:
                                if (act->unk828[target][hitNo] != 0) {
                                    ACT_HIT(target, hitNo) = 0x15;
                                    break;
                                }
                                ACT_HIT(target, hitNo) = 0xC;
                                if (act->unk174[target][hitNo] != 15000 && act->unk174[target][hitNo] != 20000 &&
                                    act->unk174[target][hitNo] != 25000) {
                                    act->unk174[target][hitNo] = 10000;
                                }
                                act->unk384[target][hitNo] = 0;
                                act->unkED[target][hitNo] = 0;
                                act->hp[target][hitNo] = Naibu_GetNowHp(target);
                                act->tp[target][hitNo] = Naibu_GetNowTp(target);
                                act->unk48C[target][hitNo] = SentoNaibu_GetNowCharge(target);
                                break;
                            case 4:
                            case 6:
                            case 11:
                            case 12:
                            case 13:
                                ACT_HIT(target, hitNo) = 0x18;
                                break;
                            case 7:
                            case 8:
                            case 9:
                            case 10:
                                ACT_HIT(target, hitNo) = 0x17;
                                break;
                            }
                        } else {
                            ACT_HIT(target, hitNo) = 0x16;
                        }
                    } else {
                        /* missed */
                        ACT_HIT(target, hitNo) = 0xC;
                        act->unk174[target][hitNo] = 10000;
                        act->unk384[target][hitNo] = 0;
                        act->unkED[target][hitNo] = 0;
                        act->hp[target][hitNo] = Naibu_GetNowHp(target);
                        act->tp[target][hitNo] = Naibu_GetNowTp(target);
                        act->unk48C[target][hitNo] = SentoNaibu_GetNowCharge(target);
                    }
                }
            }
            act->unk30 = -tech->unk18;
            act->unk38 = Naibu_TpZogen(cmd->unk0, act->unk30);
            act->unk28 = -1;
            if (chargeNow >= 0) {
                act->unk32 = chargeNow - 1;
            } else {
                act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -1);
            }
            act->unk2C = 0;
            act->unk34 = Naibu_GetNowHp(cmd->unk0);
        } else {
            /* the technique cannot be used */
            user = cmd->unk0;
            act->chara[1] = user;
            ACT_HIT(user, 0) = 0x1F;
            act->unk30 = -tech->unk18;
            act->unk38 = Naibu_TpZogen(cmd->unk0, act->unk30);
            act->unk28 = -1;
            act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -1);
            act->unk174[user][0] = 10000;
            act->unk384[user][0] = 0;
            act->unkED[user][0] = 0;
            act->hp[user][0] = Naibu_GetNowHp(user);
            act->tp[user][0] = Naibu_GetNowTp(user);
            act->unk48C[user][0] = SentoNaibu_GetNowCharge(user);
            if (Naibu_MsJyotaiChk(user, 4) == 1 || Naibu_CharJyotaiChk(user, 2) == 1) {
                act->unk68 |= 1;
            } else if (Naibu_CharJyotaiChk(user, 0) == 1) {
                act->unk68 |= 4;
            }
        }
        break;

    case 3:
        /* charge attack */
        waza = cmd->unkE;
        chg = &GLB_DATA->unk12024[waza];
        if (SentoNaibu_ChargeShiyoChk(cmd->unk0, waza) == 0 && Naibu_MsJyotaiChk(cmd->unk0, 2) != 1) {
            i = 0;
            if (chg->unk1B == 1 || chg->unk1B == 4 || chg->unk1B == 6 || chg->unk1B == 10) {
                if (cmd->unk1[0] < 6) {
                    for (j = 0; j < 3; j++) {
                        if (SentoNaibu_SelectChargeTaishoChk(cmd->unk0, j, waza) == 0) {
                            cmdTargets[i++] = j;
                        }
                    }
                } else {
                    for (j = 6; j < 11; j++) {
                        if (SentoNaibu_SelectChargeTaishoChk(cmd->unk0, j, waza) == 0) {
                            cmdTargets[i++] = j;
                        }
                    }
                }
                cmdTargets[i] = 0xFF;
            } else if (chg->unk1B == 5) {
                for (j = 0; j < 11; j++) {
                    if (SentoNaibu_SelectChargeTaishoChk(cmd->unk0, j, waza) == 0) {
                        cmdTargets[i++] = j;
                    }
                    cmdTargets[i] = 0xFF;
                }
            }
            if (i != 0) {
                num = i;
            }
            nHit = 0;
            SK_WeaponTypeSet(cmd->unk0, weapons);
            countered = 0;
            for (i = 0; i < num; i++) {
                hitFlag[i] = 1;
                target = cmdTargets[i];
                if (SK_ChargeTypeCheck(waza, cmd->unk10, 1) == 1 && chg->unk1A != 5) {
                    /* a melee charge is taken by a covering unit unless the side can counter */
                    start = 0;
                    if (target < 6) {
                        end = 3;
                    } else {
                        start = 6;
                        end = 11;
                    }
                    for (j = start; j < end; j++) {
                        if (SentoNaibu_SentoTokushuChk(j, 6) > 0) {
                            break;
                        }
                    }
                    if (j == end) {
                        for (j = start; j < end; j++) {
                            if (SentoNaibu_SentoTokushuChk(j, 4) > 0 && Naibu_MsJyotaiChk(j, 6) == 0) {
                                target = j;
                                if (j >= 6) {
                                    D_005EC5C0[1] = 1;
                                } else {
                                    D_005EC5C0[0] = 1;
                                }
                                break;
                            }
                        }
                    }
                }
                for (hitNo = 0; hitNo < 1; hitNo++) {
                    dmg.charge = 0;
                    dmg.tp = 0;
                    dmg.hp = 0;
                    if (SentoNaibu_SelectChargeTaishoChk(cmd->unk0, target, waza) == -1) {
                        if (chg->unk1B != 0 && chg->unk1B != 3) {
                            continue;
                        }
                        for (j = 0; j < 11; j++) {
                            if (order[j] != 0xFF && SentoNaibu_SelectChargeTaishoChk(cmd->unk0, order[j], waza) != -1) {
                                if (target < 6) {
                                    if (order[j] < 3) {
                                        target = order[j];
                                        break;
                                    }
                                } else if (order[j] >= 6) {
                                    target = order[j];
                                    break;
                                }
                            }
                        }
                        if (j == 11) {
                            target = cmd->unk0;
                        }
                    }
                    actTargets[nHit++] = target;
                    targetHayasa = SentoNaibu_GetHayasa(target);
                    tokushu = 0;
                    flags = 0;
                    kaijyo = 0;
                    if (chg->unk1A == 6) {
                        /* a combination: one swing per weapon slot of the table */
                        if (waza < 0x31) {
                            first = D_0059DF40[waza - 0x2B];
                            last = D_0059DF40[waza - 0x2A];
                        } else {
                            first = D_0059DF40[D_0059DE20[waza - 0x31] - 0x2B];
                            last = D_0059DF40[D_0059DE20[waza - 0x31] - 0x2A];
                        }
                    } else {
                        first = 0;
                        last = 1;
                    }
                    nGuard = 0;
                    nMiss = 0;
                    nNoHit = 0;
                    nSwing = last - first;
                    swing = 0;
                    crit = 0;
                    for (; first < last; first++, swing++) {
                        if (chg->unk1A == 6) {
                            weapon = weapons[D_0059DF48[first]];
                            if (weapon == 9 || weapon == 0xFFFF) {
                                continue;
                            }
                        } else {
                            weapon = cmd->unk10;
                        }
                        if (swing == 0) {
                            user = cmd->unk0;
                            results = &act->hit[0].result;
                            if (SK_ChargeTypeCheck(waza, weapon, 1) == 1 && chg->unk1A != 5) {
                                start = 0;
                                if (target < 6) {
                                    end = 3;
                                } else {
                                    start = 6;
                                    end = 11;
                                }
                                for (j = start; j < end; j++) {
                                    if (SentoNaibu_SentoTokushuChk(j, 6) > 0 && Naibu_MsJyotaiChk(j, 4) == 0 &&
                                        Naibu_MsJyotaiChk(j, 2) == 0 && Naibu_MsJyotaiChk(j, 6) == 0 &&
                                        Naibu_CharJyotaiChk(j, 2) == 0 && Naibu_CharJyotaiChk(j, 1) == 0) {
                                        act->unk1D[hitNo] = j;
                                        act->unk174[j][hitNo] = 0;
                                        act->unkED[j][hitNo] = 0;
                                        act->hp[j][hitNo] = Naibu_GetNowHp(j);
                                        act->tp[j][hitNo] = Naibu_GetNowTp(j);
                                        act->unk48C[j][hitNo] = SentoNaibu_GetNowCharge(j);
                                        results[j * 12 + hitNo] = 0x1C;
                                        if (func_00564268(user) == 1) {
                                            guard = 1;
                                        } else {
                                            guard = 0;
                                        }
                                        if (guard == 0) {
                                            if (func_005642C8(user, skCounterShotWeapon[j]) == 1) {
                                                guard = 1;
                                            } else {
                                                guard = 0;
                                            }
                                        }
                                        if (guard == 0) {
                                            if (func_005643C0(user, skCounterShotWeapon[j]) == 1) {
                                                guard = 1;
                                            } else {
                                                guard = 0;
                                            }
                                        }
                                        if (guard == 0) {
                                            res = func_005621A0(j, user, skCounterShotWeapon[j], &dmg, 0);
                                            if (res & 2) {
                                                flags |= (Naibu_CharJyotaiChk(user, 4) == 1) ? 0x01000000 : 0x02000000;
                                            }
                                            act->unk2C = 0;
                                            act->unk30 = 0;
                                            act->unk34 = Naibu_GetNowHp(user);
                                            act->unk10 = weapon;
                                            act->unk38 = Naibu_GetNowTp(user);
                                            func_00562538(j, user, &dmg);
                                            act->unk174[user][hitNo] = dmg.hp;
                                            act->unk384[user][hitNo] = dmg.tp;
                                            act->unkED[user][hitNo] = dmg.charge;
                                            results[user * 12 + hitNo] = (res & 1) ? 0xE : 0xD;
                                            bit = 1;
                                            nChar = 0;
                                            nMs = 0;
                                            func_00562710(user, skCounterShotWeapon[j], &flags);
                                            k = 0;
                                            do {
                                                if (flags & bit) {
                                                    if (k < 21) {
                                                        if (Naibu_SetMsJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                                            msList[nMs++] = k;
                                                            act->unk828[user][hitNo] |= bit;
                                                        }
                                                    } else if (Naibu_SetCharJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                                        charList[nChar++] = k;
                                                        act->unk828[user][hitNo] |= bit;
                                                    }
                                                }
                                                k++;
                                                bit <<= 1;
                                            } while (k < 32);
                                        } else {
                                            dmg.hp = 0;
                                            act->unk174[user][hitNo] = 0;
                                            act->unk384[user][hitNo] = 0;
                                            dmg.tp = 0;
                                            dmg.charge = 0;
                                            act->unkED[user][hitNo] = 0;
                                            results[user * 12 + hitNo] = 0x14;
                                        }
                                        act->tp[user][hitNo] = Naibu_TpZogen(user, dmg.tp);
                                        act->unk48C[user][hitNo] = SentoNaibu_ChargeZogen(user, dmg.charge);
                                        if ((act->hp[user][hitNo] = Naibu_HpZogen(user, dmg.hp)) <= 0) {
                                            results[user * 12 + hitNo] = (res & 1) ? 0x13 : 0x12;
                                        }
                                        hitNo++;
                                        break;
                                    }
                                }
                            } else if (SK_ChargeTypeCheck(waza, weapon, 2) == 1) {
                                start = 0;
                                if (target < 6) {
                                    end = 3;
                                } else {
                                    start = 6;
                                    end = 11;
                                }
                                for (j = start; j < end; j++) {
                                    if (SentoNaibu_SentoTokushuChk(j, 7) > 0 && Naibu_MsJyotaiChk(j, 4) == 0 &&
                                        Naibu_MsJyotaiChk(j, 2) == 0 && Naibu_MsJyotaiChk(j, 6) == 0 &&
                                        Naibu_CharJyotaiChk(j, 2) == 0 && Naibu_CharJyotaiChk(j, 1) == 0) {
                                        act->unk1D[hitNo] = j;
                                        act->unk174[j][hitNo] = 0;
                                        act->unkED[j][hitNo] = 0;
                                        act->hp[j][hitNo] = Naibu_GetNowHp(j);
                                        act->tp[j][hitNo] = Naibu_GetNowTp(j);
                                        act->unk48C[j][hitNo] = SentoNaibu_GetNowCharge(j);
                                        results[j * 12 + hitNo] = 0x1D;
                                        if (func_00564268(user) == 1) {
                                            guard = 1;
                                        } else {
                                            guard = 0;
                                        }
                                        if (guard == 0) {
                                            if (func_005642C8(user, skCounterShotWeapon[j]) == 1) {
                                                guard = 1;
                                            } else {
                                                guard = 0;
                                            }
                                        }
                                        if (guard == 0) {
                                            if (func_005643C0(user, skCounterShotWeapon[j]) == 1) {
                                                guard = 1;
                                            } else {
                                                guard = 0;
                                            }
                                        }
                                        if (guard == 0) {
                                            res = func_005621A0(j, user, skCounterShotWeapon[j], &dmg, 0);
                                            if (res & 2) {
                                                flags |= (Naibu_CharJyotaiChk(user, 4) == 1) ? 0x01000000 : 0x02000000;
                                            }
                                            act->unk2C = 0;
                                            act->unk30 = 0;
                                            act->unk34 = Naibu_GetNowHp(user);
                                            act->unk10 = weapon;
                                            act->unk38 = Naibu_GetNowTp(user);
                                            func_00562538(j, user, &dmg);
                                            act->unk174[user][hitNo] = dmg.hp;
                                            act->unk384[user][hitNo] = dmg.tp;
                                            act->unkED[user][hitNo] = dmg.charge;
                                            results[user * 12 + hitNo] = (res & 1) ? 0xE : 0xD;
                                            bit = 1;
                                            nChar = 0;
                                            nMs = 0;
                                            func_00562710(user, skCounterShotWeapon[j], &flags);
                                            k = 0;
                                            do {
                                                if (flags & bit) {
                                                    if (k < 21) {
                                                        if (Naibu_SetMsJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                                            msList[nMs++] = k;
                                                            act->unk828[user][hitNo] |= bit;
                                                        }
                                                    } else if (Naibu_SetCharJyotaiIjyo(user, D_0059DEF0[k]) == 1) {
                                                        charList[nChar++] = k;
                                                        act->unk828[user][hitNo] |= bit;
                                                    }
                                                }
                                                k++;
                                                bit <<= 1;
                                            } while (k < 32);
                                        } else {
                                            dmg.hp = 0;
                                            act->unk174[user][hitNo] = 0;
                                            act->unk384[user][hitNo] = 0;
                                            dmg.tp = 0;
                                            dmg.charge = 0;
                                            act->unkED[user][hitNo] = 0;
                                            results[user * 12 + hitNo] = 0x14;
                                        }
                                        act->tp[user][hitNo] = Naibu_TpZogen(user, dmg.tp);
                                        act->unk48C[user][hitNo] = SentoNaibu_ChargeZogen(user, dmg.charge);
                                        if ((act->hp[user][hitNo] = Naibu_HpZogen(user, dmg.hp)) <= 0) {
                                            results[user * 12 + hitNo] = (res & 1) ? 0x13 : 0x12;
                                        }
                                        hitNo++;
                                        break;
                                    }
                                }
                            }
                            if (results[user * 12] != 0xFF || results[target * 12] != 0xFF) {
                                countered = 1;
                                continue;
                            }
                        }
                        if (func_00563C90(cmd->unk0, target, waza, weapon) != 1) {
                            nNoHit++;
                            continue;
                        }
                        if (chg->unk20 == 0 || chg->unk20 == 4 || Naibu_MsJyotaiChk(target, 4) == 1 ||
                            Naibu_CharJyotaiChk(target, 2) == 1) {
                            miss = 0;
                        } else {
                            miss = (targetHayasa / hayasa) * 10 - 10;
                            if (miss < 0) {
                                miss = 0;
                            }
                            if (miss > 50) {
                                miss = 50;
                            }
                        }
                        if (SENTO_RND(100) < miss) {
                            nMiss++;
                            continue;
                        }
                        guard = 0;
                        if (waza != 0x21 && waza != 0x1D && waza != 0x1F) {
                            if (func_005641F8(target) == 1 && SK_ChargeTypeCheck(waza, weapon, 1) == 1) {
                                guard = 1;
                            }
                            if (guard == 0) {
                                if (func_00564268(target) == 1 && SK_ChargeTypeCheck(waza, weapon, 2) == 1) {
                                    guard = 1;
                                }
                                if (guard == 0) {
                                    if (func_005642C8(target, weapon) == 1 && func_00562130(weapon) == 1 &&
                                        SK_ChargeTypeCheck(waza, weapon, 4) == 1) {
                                        guard = 1;
                                    }
                                    if (guard == 0) {
                                        if (func_005643C0(target, weapon) == 1 && func_00562130(weapon) == 1 &&
                                            SK_ChargeTypeCheck(waza, weapon, 4) == 0) {
                                            guard = 1;
                                        }
                                    }
                                }
                            }
                        }
                        if (guard != 0) {
                            nGuard++;
                            continue;
                        }
                        res = func_00563E08(cmd->unk0, target, waza, weapon, swing, &dmg);
                        if (waza != 0x21 && waza != 0x1D && waza != 0x1F && (res & 2)) {
                            flags |= (Naibu_CharJyotaiChk(target, 4) == 1) ? 0x01000000 : 0x02000000;
                        }
                        if (res & 1) {
                            crit = 1;
                        }
                        if (SK_ChargeTypeCheck(waza, cmd->unk10, 1) == 1 && SentoNaibu_SentoTokushuChk(target, 4) > 0) {
                            dmg.hp /= 2;
                            dmg.tp /= 2;
                            dmg.charge /= 2;
                        }
                        isFriend = target < 6;
                        if (isFriend) {
                            resist = SENTO_MS(target)->unk74;
                            resist2 = SENTO_MS(target)->unk78;
                        } else {
                            resist = SENTO_TEKI(target)->unk5C;
                            resist2 = SENTO_TEKI(target)->unk60;
                        }
                        for (k = 0; k < 3 && chg->unk1C[k] != 0xFF; k++) {
                            e = chg->unk1C[k];
                            if (SENTO_RND(100) >= D_0059DE80[e]) {
                                continue;
                            }
                            switch (e) {
                            case 0x0:
                                flags |= 0x80;
                                break;
                            case 0x1:
                                flags |= 0x100;
                                break;
                            case 0x2:
                                flags |= 0x200;
                                break;
                            case 0x3:
                                flags |= 0x400;
                                break;
                            case 0x4:
                                flags |= 0x800;
                                break;
                            case 0x5:
                                flags |= 0x1000;
                                break;
                            case 0x6:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0 && (isFriend || !(resist2 & 9)) &&
                                    SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x2000;
                                }
                                break;
                            case 0x7:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0 && (isFriend || !(resist2 & 9)) &&
                                    SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x4000;
                                }
                                break;
                            case 0x8:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0 && (isFriend || !(resist2 & 0xA)) &&
                                    SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x8000;
                                }
                                break;
                            case 0x9:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0 && (isFriend || !(resist2 & 0xA)) &&
                                    SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x10000;
                                }
                                break;
                            case 0xA:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0 && (isFriend || !(resist2 & 0xC)) &&
                                    SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x20000;
                                }
                                break;
                            case 0xB:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0 && (isFriend || !(resist2 & 0xC)) &&
                                    SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x40000;
                                }
                                break;
                            case 0xC:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                    if (resist & 1) {
                                        SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 1);
                                        if ((RND_Godo0() >> 25) < resistCnt) {
                                            flags |= 1;
                                        }
                                    } else {
                                        flags |= 1;
                                    }
                                }
                                break;
                            case 0xD:
                            case 0xE:
                            case 0xF:
                            case 0x10:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                    if (resist & 4) {
                                        SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 4);
                                        if ((RND_Godo0() >> 25) < resistCnt) {
                                            flags |= 2;
                                        }
                                    } else {
                                        flags |= 2;
                                    }
                                }
                                break;
                            case 0x11:
                            case 0x12:
                            case 0x13:
                            case 0x14:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                    if (resist & 0x10) {
                                        SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x10);
                                        if ((RND_Godo0() >> 25) < resistCnt) {
                                            flags |= 4;
                                        }
                                    } else {
                                        flags |= 4;
                                    }
                                }
                                break;
                            case 0x15:
                            case 0x16:
                            case 0x17:
                            case 0x18:
                            case 0x19:
                            case 0x1A:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                    if (resist & 0x40) {
                                        SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x40);
                                        if ((RND_Godo0() >> 25) >= resistCnt) {
                                            break;
                                        }
                                    }
                                    if ((u8)(chg->unk1C[k] - 0x15) < 2) {
                                        flags |= 0x200000;
                                    } else if (chg->unk1C[k] == 0x17) {
                                        flags |= 0x400000;
                                    } else {
                                        flags |= 0x800000;
                                    }
                                }
                                break;
                            case 0x1B:
                            case 0x1C:
                                if (SentoNaibu_SentoTokushuChk(target, 0xE) <= 0) {
                                    if (resist & 0x100) {
                                        SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x100);
                                        if ((RND_Godo0() >> 25) >= resistCnt) {
                                            break;
                                        }
                                    }
                                    flags |= (Naibu_CharJyotaiChk(target, 4) == 1) ? 0x01000000 : 0x02000000;
                                }
                                break;
                            case 0x1D:
                                if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x08000000;
                                }
                                break;
                            case 0x1E:
                                if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x10000000;
                                }
                                break;
                            case 0x1F:
                                if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x04000000;
                                }
                                break;
                            case 0x20:
                                if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 8;
                                }
                                break;
                            case 0x21:
                                if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x10;
                                }
                                break;
                            case 0x22:
                                if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x20;
                                }
                                break;
                            case 0x23:
                                if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                    flags |= 0x20000000;
                                }
                                break;
                            case 0x24:
                                kaijyo |= 1;
                                break;
                            case 0x25:
                                kaijyo |= 2;
                                break;
                            case 0x26:
                                kaijyo |= 4;
                                break;
                            case 0x27:
                                kaijyo |= 0x40;
                                break;
                            case 0x28:
                                kaijyo |= 0x100000;
                                break;
                            case 0x29:
                                kaijyo |= 0x200000;
                                break;
                            case 0x2A:
                                kaijyo |= 0x400000;
                                break;
                            case 0x2B:
                                kaijyo |= 0x800000;
                                break;
                            case 0x2C:
                                if (Naibu_CharJyotaiChk(target, 5) == 1) {
                                    kaijyo |= 0x01000000;
                                } else {
                                    kaijyo |= 0x02000000;
                                }
                                break;
                            case 0x2D:
                                kaijyo |= 0x40000000;
                                break;
                            case 0x2E:
                                kaijyo |= 0x03E00000;
                                break;
                            case 0x2F:
                                kaijyo |= 0x20001FB8;
                                break;
                            case 0x30:
                                if (!(tokushu & 0xE0)) {
                                    tokushu |= 1;
                                }
                                break;
                            case 0x31:
                                if (!(tokushu & 0xE0)) {
                                    tokushu |= 2;
                                }
                                break;
                            case 0x32:
                                if (!(tokushu & 0xE0)) {
                                    tokushu |= 4;
                                }
                                break;
                            case 0x33:
                                if (!(tokushu & 0xE0)) {
                                    tokushu |= 8;
                                }
                                break;
                            case 0x34:
                                tokushu |= 0x10;
                                break;
                            case 0x35:
                                tokushu |= 0x20;
                                break;
                            case 0x36:
                                if (chg->unk1C[k + 1] == 0x30) {
                                    tokushu |= 0x40;
                                } else if (chg->unk1C[k + 1] == 0x31) {
                                    tokushu |= 0x80;
                                }
                                break;
                            case 0x37:
                                tokushu |= 0x01000000;
                                if (cmd->unk0 < 6) {
                                    D_005EC5C8[0] |= 2;
                                } else {
                                    D_005EC5C8[1] |= 2;
                                }
                                break;
                            case 0x39:
                                tokushu |= 0x200;
                                if (cmd->unk0 < 6) {
                                    D_005EC5C8[0] |= 1;
                                } else {
                                    D_005EC5C8[1] |= 1;
                                }
                                break;
                            case 0x3A:
                                tokushu |= 0x400;
                                if (cmd->unk0 < 6) {
                                    D_005EC5C8[0] |= 4;
                                } else {
                                    D_005EC5C8[1] |= 4;
                                }
                                break;
                            case 0x3B:
                                tokushu |= 0x800;
                                break;
                            case 0x3C:
                                tokushu |= 0x1000;
                                break;
                            case 0x3D:
                                tokushu |= 0x2000;
                                break;
                            case 0x3E:
                                tokushu |= 0x4000;
                                break;
                            case 0x3F:
                                tokushu |= 0x8000;
                                break;
                            case 0x40:
                                tokushu |= 0x10000;
                                break;
                            case 0x41:
                                tokushu |= 0x20000;
                                break;
                            case 0x42:
                                tokushu |= 0x40000;
                                break;
                            }
                        }
                    }
                    if (countered != 1) {
                        func_00562538(cmd->unk0, target, &dmg);
                        if (nSwing == nNoHit) {
                            act->unk174[target][hitNo] = 10000;
                        } else if (nSwing == nMiss) {
                            act->unk174[target][hitNo] = 10000;
                        } else if (nSwing == nGuard) {
                            act->unk174[target][hitNo] = 25000;
                        } else {
                            act->unk174[target][hitNo] = dmg.hp;
                        }
                        act->unk384[target][hitNo] = dmg.tp;
                        act->unkED[target][hitNo] = dmg.charge;
                        if (dmg.hp < 0) {
                            if (crit == 1) {
                                ACT_HIT(target, hitNo) = 0xE;
                            } else {
                                ACT_HIT(target, hitNo) = 0xD;
                            }
                        }
                        act->tp[target][hitNo] = Naibu_TpZogen(target, dmg.tp);
                        act->unk48C[target][hitNo] = SentoNaibu_ChargeZogen(target, dmg.charge);
                        act->hp[target][hitNo] = Naibu_HpZogen(target, dmg.hp);
                        if (waza == 0x21 || waza == 0x1D || waza == 0x1F) {
                            skCounterShotWeapon[act->chara[0]] = act->unk10;
                        }
                        if (act->unk174[target][hitNo] != 10000 && act->unk174[target][hitNo] != 25000) {
                            if (waza != 0xF && waza != 0x21 && waza != 0x1D && waza != 0x1F && waza != 0x2A &&
                                waza != 0x5B) {
                                func_00562710(target, act->unk10, &flags);
                            }
                            if (act->hp[target][hitNo] > 0) {
                                bit = 1;
                                nChar = 0;
                                nMs = 0;
                                k = 0;
                                do {
                                    if (flags & bit) {
                                        if (k < 21) {
                                            if (Naibu_SetMsJyotaiIjyo(target, D_0059DEF0[k]) == 1) {
                                                msList[nMs++] = k;
                                                act->unk828[target][hitNo] |= bit;
                                            }
                                        } else if (Naibu_SetCharJyotaiIjyo(target, D_0059DEF0[k]) == 1) {
                                            charList[nChar++] = k;
                                            act->unk828[target][hitNo] |= bit;
                                        }
                                    }
                                    if (kaijyo & bit) {
                                        if (k < 21) {
                                            if (Naibu_SetMsJyotaiKaijyo(target, D_0059DF18[k]) == 1) {
                                                msList[nMs++] = k | 0x80;
                                                act->unkA38[target][hitNo] |= bit;
                                            }
                                        } else if (Naibu_SetCharJyotaiKaijyo(target, D_0059DF18[k]) == 1) {
                                            charList[nChar++] = k | 0x80;
                                            act->unkA38[target][hitNo] |= bit;
                                        }
                                    }
                                    k++;
                                    bit <<= 1;
                                } while (k < 32);
                                if (act->unk174[target][hitNo] == 10000 &&
                                    (act->unk828[target][hitNo] != 0 || act->unkA38[target][hitNo] != 0)) {
                                    act->unk174[target][hitNo] = 0;
                                }
                                bit = 1;
                                k = 0;
                                do {
                                    if (tokushu & bit) {
                                        if ((u32)(k - 4) < 4) {
                                            SentoNaibu_SetSentoTokushu(user, k);
                                        } else {
                                            SentoNaibu_SetSentoTokushu(target, k);
                                        }
                                    }
                                    k++;
                                    bit <<= 1;
                                } while (k < 25);
                                switch (waza) {
                                case 35:
                                    SentoNaibu_SetSentoTokushu(target, 0x18);
                                    break;
                                case 36:
                                    SentoNaibu_SetSentoTokushu(target, 0x14);
                                    break;
                                case 38:
                                    SentoNaibu_SetSentoTokushu(target, 0x15);
                                    break;
                                case 39:
                                    SentoNaibu_SetSentoTokushu(target, 0x16);
                                    break;
                                case 41:
                                    SentoNaibu_SetSentoTokushu(target, 0x17);
                                    break;
                                }
                            } else if ((u32)(waza - 0x23) >= 2 && waza != 0x27) {
                                if (res & 1) {
                                    ACT_HIT(target, hitNo) = 0x13;
                                } else {
                                    ACT_HIT(target, hitNo) = 0x12;
                                }
                            }
                        }
                    }
                }
                if (countered == 1) {
                    break;
                }
            }
            cost = chg->unk18;
            act->unk28 = -cost;
            act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -cost);
            act->unk2C = 0;
            act->unk34 = Naibu_GetNowHp(cmd->unk0);
            act->unk30 = 0;
            act->unk38 = Naibu_GetNowTp(cmd->unk0);
        } else {
            /* the charge attack cannot be used */
            user = cmd->unk0;
            act->chara[1] = user;
            ACT_HIT(user, 0) = 0x1F;
            cost = chg->unk18;
            act->unk28 = -cost;
            act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -cost);
            act->unk174[user][0] = 10000;
            act->unk384[user][0] = 0;
            act->unkED[user][0] = 0;
            act->hp[user][0] = Naibu_GetNowHp(user);
            act->tp[user][0] = Naibu_GetNowTp(user);
            act->unk48C[user][0] = SentoNaibu_GetNowCharge(user);
            if (Naibu_MsJyotaiChk(user, 4) == 1 || Naibu_CharJyotaiChk(user, 2) == 1) {
                act->unk68 |= 1;
            } else if (Naibu_MsJyotaiChk(user, 2) == 1) {
                act->unk68 |= 8;
            }
        }
        break;

    case 4:
        /* item */
        waza = cmd->unkE;
        item = &GLB_DATA->unkBC94[GLB_DATA->unk22FC[waza].unk20];
        if (SentoNaibu_ItemShiyoChk(cmd->unk0, waza) == 0) {
            i = 0;
            switch (item->unk2) {
            case 1:
            case 4:
            case 6:
            case 10:
                if (cmd->unk1[0] < 6) {
                    for (j = 0; j < 3; j++) {
                        if (SentoNaibu_SelectItemTaishoChk(j, waza) == 0) {
                            cmdTargets[i++] = j;
                        }
                    }
                    cmdTargets[i] = 0xFF;
                } else {
                    for (j = 6; j < 11; j++) {
                        if (SentoNaibu_SelectItemTaishoChk(j, waza) == 0) {
                            cmdTargets[i++] = j;
                        }
                    }
                    cmdTargets[i] = 0xFF;
                }
                break;
            case 5:
                for (j = 0; j < 11; j++) {
                    if (SentoNaibu_SelectItemTaishoChk(j, waza) == 0) {
                        cmdTargets[i++] = j;
                    }
                    cmdTargets[i] = 0xFF;
                }
                break;
            }
            chargeNow = -1;
            if (i != 0) {
                num = i;
            }
            nHit = 0;
            for (i = 0; i < num; i++) {
                hitFlag[i] = 1;
                target = cmdTargets[i];
                for (hitNo = 0; hitNo < 1; hitNo++) {
                    dmg.charge = 0;
                    dmg.tp = 0;
                    dmg.hp = 0;
                    tokushu = 0;
                    flags = 0;
                    kaijyo = 0;
                    if (SentoNaibu_SelectItemTaishoChk(target, waza) == -1 || Naibu_MsJyotaiChk(target, 6) == 1) {
                        if (item->unk2 == 0 || item->unk2 == 3) {
                            if (Naibu_MsJyotaiChk(target, 6) == 1) {
                                for (j = 0; j < 2 && item->unk3[j] != 0x27; j++) {
                                    if (item->unk3[j] == 0x41) {
                                        /* revive another enemy of the same kind */
                                        other = 11;
                                        for (n = 0; n < 11; n++) {
                                            if (order[n] != 0xFF && SentoNaibu_SelectItemTaishoChk(order[n], waza) != -1 &&
                                                order[n] >= 6) {
                                                other = order[n];
                                                if (GLB_DATA->unk12F60[target - 6].unk0 ==
                                                    GLB_DATA->unk12F60[other - 6].unk0) {
                                                    break;
                                                }
                                            }
                                        }
                                        if (other != 11) {
                                            target = other;
                                            goto found;
                                        }
                                    }
                                }
                                if (j >= 2) {
                                    target = cmd->unk0;
                                }
                            } else {
                                target = cmd->unk0;
                            }
                        } else if (waza != 0x374) {
                            continue;
                        }
                    }
                found:
                    actTargets[nHit++] = target;
                    SentoNaibu_GetHayasa(target);
                    if (item->unk1 == 4) {
                        if (item->unk3[0] == 0x42) {
                            ACT_HIT(target, 0) = 8;
                        } else if (item->unk3[0] == 0x41) {
                            GLB_DATA->unk22463[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[target - 6].unk0].unk2] = 1;
                        }
                    } else if (item->unk1 == 0) {
                        if ((u16)(waza - 0x354) < 6) {
                            dmg.hp = D_0059DEC8[waza - 0x354];
                        }
                        if ((u32)(waza - 0x35A) < 3 && Naibu_MsJyotaiChk(target, 6) == 1) {
                            dmg.hp = D_0059DEC8[waza - 0x354];
                            if (target < 6) {
                                if (D_005EC5C8[0] != 0) {
                                    tokushu = (D_005EC5C8[0] & 1) << 9;
                                    if (D_005EC5C8[0] & 2) {
                                        tokushu |= 0x01000000;
                                    }
                                    if (D_005EC5C8[0] & 4) {
                                        tokushu |= 0x400;
                                    }
                                }
                            } else if (D_005EC5C8[1] != 0) {
                                tokushu = (D_005EC5C8[1] & 1) << 9;
                                if (D_005EC5C8[1] & 2) {
                                    tokushu |= 0x01000000;
                                }
                                if (D_005EC5C8[1] & 4) {
                                    tokushu |= 0x400;
                                }
                            }
                        }
                        if ((u16)(waza - 0x368) < 3) {
                            dmg.charge = D_0059DEE0[waza - 0x368];
                        }
                    } else if (item->unk1 == 3) {
                        if ((u16)(waza - 0x370) < 3) {
                            dmg.tp = D_0059DEE8[waza - 0x370];
                        }
                    }
                    isFriend = target < 6;
                    if (isFriend) {
                        resist = SENTO_MS(target)->unk74;
                        resist2 = SENTO_MS(target)->unk78;
                    } else {
                        resist = SENTO_TEKI(target)->unk5C;
                        resist2 = SENTO_TEKI(target)->unk60;
                    }
                    for (k = 0; k < 2 && item->unk3[k] != 0xFF; k++) {
                        e = item->unk3[k];
                        if (SENTO_RND(100) >= D_0059DE80[e]) {
                            continue;
                        }
                        switch (e) {
                        case 0x0:
                            flags |= 0x80;
                            break;
                        case 0x1:
                            flags |= 0x100;
                            break;
                        case 0x2:
                            flags |= 0x200;
                            break;
                        case 0x3:
                            flags |= 0x400;
                            break;
                        case 0x4:
                            flags |= 0x800;
                            break;
                        case 0x5:
                            flags |= 0x1000;
                            break;
                        case 0x6:
                            if ((isFriend || !(resist2 & 9)) && SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x2000;
                            }
                            break;
                        case 0x7:
                            if ((isFriend || !(resist2 & 9)) && SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x4000;
                            }
                            break;
                        case 0x8:
                            if ((isFriend || !(resist2 & 0xA)) && SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x8000;
                            }
                            break;
                        case 0x9:
                            if ((isFriend || !(resist2 & 0xA)) && SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x10000;
                            }
                            break;
                        case 0xA:
                            if ((isFriend || !(resist2 & 0xC)) && SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x20000;
                            }
                            break;
                        case 0xB:
                            if ((isFriend || !(resist2 & 0xC)) && SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x40000;
                            }
                            break;
                        case 0xC:
                            if (resist & 1) {
                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 1);
                                if ((RND_Godo0() >> 25) < resistCnt) {
                                    flags |= 1;
                                }
                            } else {
                                flags |= 1;
                            }
                            break;
                        case 0xD:
                        case 0xE:
                        case 0xF:
                        case 0x10:
                            if (resist & 4) {
                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 4);
                                if ((RND_Godo0() >> 25) < resistCnt) {
                                    flags |= 2;
                                }
                            } else {
                                flags |= 2;
                            }
                            break;
                        case 0x11:
                        case 0x12:
                        case 0x13:
                        case 0x14:
                            if (resist & 0x10) {
                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x10);
                                if ((RND_Godo0() >> 25) < resistCnt) {
                                    flags |= 4;
                                }
                            } else {
                                flags |= 4;
                            }
                            break;
                        case 0x15:
                        case 0x16:
                        case 0x17:
                        case 0x18:
                        case 0x19:
                        case 0x1A:
                            if (resist & 0x40) {
                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x40);
                                if ((RND_Godo0() >> 25) >= resistCnt) {
                                    break;
                                }
                            }
                            if ((u8)(item->unk3[k] - 0x15) < 2) {
                                flags |= 0x200000;
                            } else if (item->unk3[k] == 0x17) {
                                flags |= 0x400000;
                            } else {
                                flags |= 0x800000;
                            }
                            break;
                        case 0x1B:
                        case 0x1C:
                            if (resist & 0x100) {
                                SENTO_RESIST_CHANCE(resistCnt, isFriend, target, 0x100);
                                if ((RND_Godo0() >> 25) >= resistCnt) {
                                    break;
                                }
                            }
                            flags |= (Naibu_CharJyotaiChk(target, 4) == 1) ? 0x01000000 : 0x02000000;
                            break;
                        case 0x1D:
                            if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x08000000;
                            }
                            break;
                        case 0x1E:
                            if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x10000000;
                            }
                            break;
                        case 0x1F:
                            if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x04000000;
                            }
                            break;
                        case 0x20:
                            if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 8;
                            }
                            break;
                        case 0x21:
                            if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x10;
                            }
                            break;
                        case 0x22:
                            if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x20;
                            }
                            break;
                        case 0x23:
                            if (SentoNaibu_SentoTokushuChk(target, 0xC) <= 0) {
                                flags |= 0x20000000;
                            }
                            break;
                        case 0x24:
                            kaijyo |= 1;
                            break;
                        case 0x25:
                            kaijyo |= 2;
                            break;
                        case 0x26:
                            kaijyo |= 4;
                            break;
                        case 0x27:
                            kaijyo |= 0x40;
                            break;
                        case 0x28:
                            kaijyo |= 0x100000;
                            break;
                        case 0x29:
                            kaijyo |= 0x200000;
                            break;
                        case 0x2A:
                            kaijyo |= 0x400000;
                            break;
                        case 0x2B:
                            kaijyo |= 0x800000;
                            break;
                        case 0x2C:
                            if (Naibu_CharJyotaiChk(target, 5) == 1) {
                                kaijyo |= 0x01000000;
                            } else {
                                kaijyo |= 0x02000000;
                            }
                            break;
                        case 0x2D:
                            kaijyo |= 0x40000000;
                            break;
                        case 0x2E:
                            kaijyo |= 0x03E00000;
                            break;
                        case 0x2F:
                            kaijyo |= 0x20001FB8;
                            break;
                        case 0x30:
                            tokushu |= 1;
                            break;
                        case 0x31:
                            tokushu |= 2;
                            break;
                        case 0x32:
                            tokushu |= 4;
                            break;
                        case 0x33:
                            tokushu |= 8;
                            break;
                        case 0x34:
                            tokushu |= 0x10;
                            break;
                        case 0x35:
                            tokushu |= 0x20;
                            break;
                        case 0x36:
                            tokushu |= 0x40;
                            break;
                        case 0x37:
                            tokushu |= 0x01000000;
                            if (cmd->unk0 < 6) {
                                D_005EC5C8[0] |= 2;
                            } else {
                                D_005EC5C8[1] |= 2;
                            }
                            break;
                        case 0x38:
                            tokushu |= 0x100;
                            break;
                        case 0x39:
                            tokushu |= 0x200;
                            if (cmd->unk0 < 6) {
                                D_005EC5C8[0] |= 1;
                            } else {
                                D_005EC5C8[1] |= 1;
                            }
                            break;
                        case 0x3A:
                            tokushu |= 0x400;
                            if (cmd->unk0 < 6) {
                                D_005EC5C8[0] |= 4;
                            } else {
                                D_005EC5C8[1] |= 4;
                            }
                            break;
                        case 0x3B:
                            tokushu |= 0x800;
                            break;
                        case 0x3C:
                            tokushu |= 0x1000;
                            break;
                        case 0x3D:
                            tokushu |= 0x2000;
                            break;
                        case 0x3E:
                            tokushu |= 0x4000;
                            break;
                        case 0x3F:
                            tokushu |= 0x8000;
                            break;
                        case 0x40:
                            tokushu |= 0x10000;
                            break;
                        case 0x41:
                            tokushu |= 0x20000;
                            break;
                        case 0x42:
                            tokushu |= 0x40000;
                            break;
                        }
                    }
                    if (item->unk1 == 0 || item->unk1 == 3) {
                        ACT_HIT(target, hitNo) = ((u32)(waza - 0x362) >= 6) ? 0x19 : 0x1A;
                    }
                    act->unk174[target][hitNo] = dmg.hp;
                    act->unk384[target][hitNo] = dmg.tp;
                    act->unkED[target][hitNo] = dmg.charge;
                    act->tp[target][hitNo] = Naibu_TpZogen(target, dmg.tp);
                    if (cmd->unk0 == target) {
                        chargeNow = SentoNaibu_GetNowCharge(target);
                        if (dmg.charge <= 0) {
                            act->unk48C[target][hitNo] =
                                SentoNaibu_ChargeZogen(target, (s8)(chargeNow + dmg.charge - 1) - chargeNow);
                        } else {
                            act->unk48C[target][hitNo] = SentoNaibu_ChargeZogen(target, dmg.charge);
                            chargeNow = dmg.charge + 1;
                        }
                    } else {
                        act->unk48C[target][hitNo] = SentoNaibu_ChargeZogen(target, dmg.charge);
                    }
                    bit = 1;
                    nChar = 0;
                    nMs = 0;
                    k = 0;
                    act->hp[target][hitNo] = Naibu_HpZogen(target, dmg.hp);
                    do {
                        if (flags & bit) {
                            if (k < 21) {
                                switch (Naibu_SetMsJyotaiIjyo(target, D_0059DEF0[k])) {
                                case 1:
                                    msList[nMs++] = k;
                                    act->unk828[target][hitNo] |= bit;
                                    break;
                                case 2:
                                    if (k >= 7) {
                                        act->unk174[target][hitNo] = 20000;
                                    } else {
                                        act->unk174[target][hitNo] = 15000;
                                    }
                                    break;
                                case 3:
                                    act->unk174[target][hitNo] = 20000;
                                    break;
                                }
                            } else {
                                switch (Naibu_SetCharJyotaiIjyo(target, D_0059DEF0[k])) {
                                case 1:
                                    charList[nChar++] = k;
                                    act->unk828[target][hitNo] |= bit;
                                    break;
                                case 2:
                                    act->unk174[target][hitNo] = 15000;
                                    break;
                                case 3:
                                    act->unk174[target][hitNo] = 15000;
                                    break;
                                }
                            }
                        }
                        if (kaijyo & bit) {
                            if (k < 21) {
                                if (Naibu_SetMsJyotaiKaijyo(target, D_0059DF18[k]) == 1) {
                                    msList[nMs++] = k | 0x80;
                                    act->unkA38[target][hitNo] |= bit;
                                } else {
                                    act->unk174[target][hitNo] = 10000;
                                }
                            } else if (Naibu_SetCharJyotaiKaijyo(target, D_0059DF18[k]) == 1) {
                                charList[nChar++] = k | 0x80;
                                act->unkA38[target][hitNo] |= bit;
                            } else {
                                act->unk174[target][hitNo] = 10000;
                            }
                        }
                        k++;
                        bit <<= 1;
                    } while (k < 32);
                    if (act->unk174[target][hitNo] == 10000 &&
                        (act->unk828[target][hitNo] != 0 || act->unkA38[target][hitNo] != 0)) {
                        act->unk174[target][hitNo] = 0;
                    }
                    bit = 1;
                    k = 0;
                    do {
                        if (tokushu & bit) {
                            SentoNaibu_SetSentoTokushu(target, k);
                        }
                        k++;
                        bit <<= 1;
                    } while (k < 25);
                }
            }
            act->unk28 = -1;
            if (chargeNow >= 0) {
                act->unk32 = chargeNow - 1;
            } else {
                act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -1);
            }
            if (item->unk5 == 1) {
                Naibu_ItemZogen(waza, -1);
            }
            act->unk2C = 0;
            act->unk34 = Naibu_GetNowHp(cmd->unk0);
            act->unk30 = 0;
            act->unk38 = Naibu_GetNowTp(cmd->unk0);
        } else {
            act->unk174[0][0] = 0;
            act->unk384[0][0] = 0;
            act->unkED[0][0] = 0;
            act->hit[0].result = 0xB;
            act->chara[1] = cmd->unk0;
            act->unk12 = 1;
            act->hp[0][0] = Naibu_GetNowHp(target);
            act->tp[0][0] = Naibu_GetNowTp(target);
            act->unk48C[0][0] = SentoNaibu_GetNowCharge(target);
        }
        break;

    case 5:
        /* charge up */
        if (SentoNaibu_GetNowCharge(cmd->unk0) >= 0) {
            ACT_HIT(cmd->unk0, 0) = 4;
            act->unk28 = 0;
            act->unk48C[0][0] = act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, 0);
            act->unk12 = 1;
            D_005EC4C0[cmd->unk0] = 1;
            act->unk174[cmd->unk0][0] = 0;
            act->unk384[cmd->unk0][0] = 0;
            act->unkED[cmd->unk0][0] = act->unk28;
            act->hp[cmd->unk0][0] = Naibu_GetNowHp(cmd->unk0);
            act->tp[cmd->unk0][0] = Naibu_GetNowTp(cmd->unk0);
            act->unk48C[cmd->unk0][0] = act->unk32;
        } else {
            act->unk174[0][0] = 0;
            act->unk384[0][0] = 0;
            act->unkED[0][0] = 0;
            act->hit[0].result = 0xB;
            act->chara[1] = cmd->unk0;
            act->hp[0][0] = Naibu_GetNowHp(target);
            act->tp[0][0] = Naibu_GetNowTp(target);
            act->unk48C[0][0] = SentoNaibu_GetNowCharge(target);
        }
        break;

    case 6:
        /* guard */
        ACT_HIT(cmd->unk0, 0) = 5;
        act->unk28 = 0;
        if (act->chara[0] < 6) {
            armor = SENTO_MS(act->chara[0])->unk74;
        } else {
            armor = SENTO_TEKI(act->chara[0])->unk5C;
        }
        act->unk32 = SentoNaibu_ChargeZogen(act->chara[0], (armor & 0x04000000) ? 2 : 1);
        act->unk12 = 1;
        act->unk174[cmd->unk0][0] = 0;
        act->unk384[cmd->unk0][0] = 0;
        act->unkED[cmd->unk0][0] = 0;
        act->hp[cmd->unk0][0] = Naibu_GetNowHp(cmd->unk0);
        act->tp[cmd->unk0][0] = Naibu_GetNowTp(cmd->unk0);
        act->unk48C[cmd->unk0][0] = SentoNaibu_GetNowCharge(cmd->unk0);
        break;

    case 7:
        act->unk28 = 1;
        ACT_HIT(cmd->unk0, 0) = 7;
        act->unk12 = 1;
        act->unk174[cmd->unk0][0] = 0;
        act->unk384[cmd->unk0][0] = 0;
        act->unkED[cmd->unk0][0] = 0;
        act->hp[cmd->unk0][0] = Naibu_GetNowHp(cmd->unk0);
        act->tp[cmd->unk0][0] = Naibu_GetNowTp(cmd->unk0);
        act->unk48C[cmd->unk0][0] = SentoNaibu_GetNowCharge(cmd->unk0);
        break;

    case 8:
        /* escape: compare the speed with the mean speed of the other side */
        cnt = 0;
        targetHayasa = 0;
        cost = SentoNaibu_GetNowCharge(cmd->unk0);
        act->unk28 = -cost;
        act->unk32 = SentoNaibu_ChargeZogen(cmd->unk0, -cost);
        if (act->chara[0] < 6) {
            i = 6;
            do {
                if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF && Naibu_MsJyotaiChk(i, 6) == 0) {
                    cnt++;
                    targetHayasa += SentoNaibu_GetHayasa(i);
                }
                i++;
            } while (i < 11);
        } else {
            i = 0;
            do {
                if (GLB_DATA->unkB89[i] != 0xFF && Naibu_MsJyotaiChk(i, 6) == 0) {
                    cnt++;
                    targetHayasa += SentoNaibu_GetHayasa(i);
                }
                i++;
            } while (i < 3);
        }
        results = &act->hit[0].result;
        targetHayasa /= cnt;
        if (hayasa < targetHayasa) {
            ratio = targetHayasa / hayasa;
            if (ratio > 5.0) {
                ratio = 5.0f;
            }
            rate = (30.0f - ratio * 10.0f) + (f32)(((s8)act->unk28 < 0 ? -(s8)act->unk28 : (s8)act->unk28) * 10);
        } else {
            ratio = hayasa / targetHayasa;
            if (ratio > 5.0) {
                ratio = 5.0f;
            }
            rate = ratio * 20.0f + (f32)(((s8)act->unk28 < 0 ? -(s8)act->unk28 : (s8)act->unk28) * 10);
        }
        rate -= 20.0f;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        if ((f32)(u32)SENTO_RND(100) < rate) {
            /* escaped, taking up to two allies along */
            act->chara[1] = cmd->unk0;
            escCount = 1;
            results[cmd->unk0 * 12] = 8;
            act->unk174[cmd->unk0][0] = 0;
            act->unk384[cmd->unk0][0] = 0;
            act->unkED[cmd->unk0][0] = act->unk28;
            act->hp[cmd->unk0][0] = Naibu_GetNowHp(cmd->unk0);
            act->tp[cmd->unk0][0] = Naibu_GetNowTp(cmd->unk0);
            act->unk48C[cmd->unk0][0] = act->unk32;
            other = SENTO_RND(3);
            if (other == cmd->unk0) {
                other++;
                if (other >= 3) {
                    other = 0;
                }
            }
            if (GLB_DATA->unkB89[other] != 0xFF) {
                act->chara[2] = other;
                escCount = 2;
                results[other * 12] = 8;
                act->unk174[other][0] = 0;
                act->unk384[other][0] = 0;
                act->unkED[other][0] = 0;
                act->hp[other][0] = Naibu_GetNowHp(other);
                act->tp[other][0] = Naibu_GetNowTp(other);
                act->unk48C[other][0] = SentoNaibu_GetNowCharge(other);
            }
            other++;
            if (other >= 3) {
                other = 0;
            }
            if (other == cmd->unk0) {
                other++;
                if (other >= 3) {
                    other = 0;
                }
            }
            if (GLB_DATA->unkB89[other] != 0xFF) {
                act->chara[1 + escCount] = other;
                results[other * 12] = 8;
                act->unk174[other][0] = 0;
                act->unk384[other][0] = 0;
                escCount++;
                act->unkED[other][0] = 0;
                act->hp[other][0] = Naibu_GetNowHp(other);
                act->tp[other][0] = Naibu_GetNowTp(other);
                act->unk48C[other][0] = SentoNaibu_GetNowCharge(other);
            }
            act->chara[1 + escCount] = 0xFF;
        } else {
            act->chara[1] = cmd->unk0;
            results[cmd->unk0 * 12] = 9;
            act->unk174[cmd->unk0][0] = 0;
            act->unk384[cmd->unk0][0] = 0;
            act->unkED[cmd->unk0][0] = act->unk28;
            act->hp[cmd->unk0][0] = Naibu_GetNowHp(cmd->unk0);
            act->tp[cmd->unk0][0] = Naibu_GetNowTp(cmd->unk0);
            act->unk48C[cmd->unk0][0] = act->unk32;
        }
        act->unk12 = 1;
        break;

    case 0:
        /* nothing */
        ACT_HIT(cmd->unk0, 0) = 0x1E;
        act->unk12 = 1;
        act->unk174[cmd->unk0][0] = 0;
        act->unk384[cmd->unk0][0] = 0;
        act->unkED[cmd->unk0][0] = 0;
        act->hp[cmd->unk0][0] = Naibu_GetNowHp(cmd->unk0);
        act->tp[cmd->unk0][0] = Naibu_GetNowTp(cmd->unk0);
        act->unk48C[cmd->unk0][0] = SentoNaibu_GetNowCharge(cmd->unk0);
        if (Naibu_MsJyotaiChk(cmd->unk0, 4) == 1 || Naibu_CharJyotaiChk(cmd->unk0, 2) == 1) {
            act->unk68 |= 1;
        }
        break;
    }

    if (counter == 1) {
        if (target < 6) {
            if (D_005EC5C0[1] == counter) {
                act->unk68 |= 0x10;
            }
        } else if (D_005EC5C0[0] == counter) {
            act->unk68 |= 0x10;
        }
    }
    if (Naibu_MsJyotaiChk(cmd->unk0, 4) == 1 || Naibu_CharJyotaiChk(cmd->unk0, 2) == 1) {
        D_005EC4C0[cmd->unk0] = 0;
    }
    j = 0;
    if (act->chara[1] != 0xFF) {
        do {
            if (Naibu_MsJyotaiChk(act->chara[1 + j], 4) == 1 || Naibu_CharJyotaiChk(act->chara[1 + j], 2) == 1) {
                D_005EC4C0[act->chara[1 + j]] = 0;
            }
            j++;
        } while (act->chara[1 + j] != 0xFF);
    }
    i = 0;
    do {
        unitState[i] = func_00564490(i);
        i++;
    } while (i < 11);
}
