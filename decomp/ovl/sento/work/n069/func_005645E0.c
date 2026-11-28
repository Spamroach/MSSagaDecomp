#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
typedef struct BlgOrgBoneWaza { s16 waza; s16 part; } BlgOrgBoneWaza;
typedef struct BlgOrgBoneChgWpn { s16 tekiNo; BlgOrgBoneWaza waza[5]; } BlgOrgBoneChgWpn;
extern BlgOrgBoneChgWpn *BLGF_LogicGetOrgBoneChargeWeapon(s32 id);
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
extern s32 SentoNaibu_BukiShiyoChk(u8 id, u16 bukiNo);
extern s32 SentoNaibu_SelectBukiTaishoChk(u8 id, u8 target, u16 bukiNo);
extern s32 SentoNaibu_GetShutokuTech(u8 id, u16 *list);
extern s32 SentoNaibu_TechShiyoChk(u8 id, u16 techNo);
extern s32 SentoNaibu_SelectTechTaishoChk(u8 userNo, u8 targetNo, u16 techNo);
extern s32 SentoNaibu_GetShutokuCharge(u8 id, u16 *list);
extern s32 SentoNaibu_ChargeShiyoChk(u8 id, u16 chargeNo);
extern s32 SentoNaibu_ChargeBukiChk(u8 id, u16 bukiNo, u16 chargeNo);
extern s32 SentoNaibu_SelectChargeTaishoChk(u8 id, u8 target, u16 chargeNo);
extern s32 Sento_GetShagekiChk(u16 no);
extern s32 func_00562130(u16 waza);
extern u8 D_0059E078[4];
extern u8 D_0059E080[2][3];
extern u8 D_005EC4D0[];
/* code */
/* Picks a random automatic command (weapon, technique, charge or nothing) and its target for battle id c->unk0. */
void func_005645E0(SentoComd *c)
{
    u8 order[4];
    u16 bukiList[8];
    s16 posList[8];
    u16 cand[32];
    u16 techList[32];
    u16 chargeList[16];
    u8 id;
    s32 isAlly;
    s32 useOrgBone;
    s32 side;
    u8 w;
    s32 mode;
    s32 i;
    s32 k;
    s32 cnt;
    s32 nBuki;
    s32 nTech;
    s32 nCharge;
    u32 a;
    u32 b;
    u8 tmp;
    u8 n;
    u8 t;
    u32 sel;
    u16 tech;
    u16 charge;
    s32 single;
    u8 kind;
    BlgOrgBoneChgWpn *bone;

    id = c->unk0;
    if (Naibu_CharJyotaiChk(id, 1) == 0) {
        return;
    }
    useOrgBone = 0;
    isAlly = id < 6;
    side = 0;
    if (!isAlly) {
        side = 1;
        useOrgBone = 1;
        if (LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2) != 2) {
            useOrgBone = 0;
        }
    }
    w = RND_Godo0() >> 25;
    if (w < D_0059E080[side][0]) {
        return;
    }
    mode = w >= D_0059E080[side][1];
    for (i = 0; i < 4; i++) {
        order[i] = D_0059E078[i];
    }
    w = 0;
    do {
        a = RND_Godo0() >> 30;
        b = RND_Godo0() >> 30;
        if (a != b) {
            tmp = order[a];
            order[a] = order[b];
            order[b] = tmp;
            w++;
        }
    } while (w < 20);
    nBuki = SentoNaibu_GetSobiBuki(id, bukiList, (u16 *)posList);
    for (i = 0; i < 4; i++) {
        n = 0;
        switch (order[i]) {
        case 1:
            for (k = 0; k < nBuki; k++) {
                if (SentoNaibu_BukiShiyoChk(id, bukiList[k]) == 0) {
                    cand[n] = bukiList[k];
                    if (posList[k] == 4) {
                        cand[n] |= 0x8000;
                    }
                    n++;
                }
            }
            if (n == 0) {
                break;
            }
            sel = ((RND_Godo0() >> 8) * n) >> 24;
            c->unkD = 1;
            c->unkE = cand[sel];
            if ((isAlly && mode == 0) || (!isAlly && mode == 1)) {
                if (func_00562130(cand[sel]) == 0 && mode == 1) {
                    if (id == 6) {
                        t = (RND_Godo0() >> 31) + 6;
                    } else if (id == 10) {
                        t = (RND_Godo0() >> 31) + 9;
                    } else {
                        t = id + (((RND_Godo0() >> 8) * 3) >> 24) - 1;
                    }
                    if (SentoNaibu_SelectBukiTaishoChk(id, t, cand[sel] & 0x7FFF) == -1) {
                        t = id;
                    }
                } else {
                    t = (((RND_Godo0() >> 8) * 5) >> 24) + 6;
                    for (cnt = 6; cnt < 11; cnt++) {
                        if (SentoNaibu_SelectBukiTaishoChk(id, t, cand[sel] & 0x7FFF) == 0) {
                            break;
                        }
                        t++;
                        if (t >= 11) {
                            t = 6;
                        }
                    }
                }
            } else if ((isAlly && mode == 1) || (!isAlly && mode == 0)) {
                if (func_00562130(cand[sel]) == 0 && mode == 1) {
                    if (id == 0) {
                        t = RND_Godo0() >> 31;
                    } else if (id == 1) {
                        t = ((RND_Godo0() >> 8) * 3) >> 24;
                    } else {
                        t = id + (RND_Godo0() >> 31) - 1;
                    }
                    if (SentoNaibu_SelectBukiTaishoChk(id, t, cand[sel] & 0x7FFF) == -1) {
                        t = id;
                    }
                } else {
                    t = ((RND_Godo0() >> 8) * 3) >> 24;
                    for (cnt = 0; cnt < 3; cnt++) {
                        if (SentoNaibu_SelectBukiTaishoChk(id, t, cand[sel] & 0x7FFF) == 0) {
                            break;
                        }
                        t++;
                        if (t >= 3) {
                            t = 0;
                        }
                    }
                }
            }
            goto setTarget;
        case 2:
            nTech = SentoNaibu_GetShutokuTech(id, techList);
            for (k = 0; k < nTech; k++) {
                if (SentoNaibu_TechShiyoChk(id, techList[k]) == 0) {
                    if (isAlly) {
                        if (techList[k] >= 0x3B && techList[k] <= 0x3E) {
                            continue;
                        }
                        if (mode != 0 && ((techList[k] >= 0x28 && techList[k] <= 0x2B) || techList[k] == 0x39 || techList[k] == 0x3A)) {
                            continue;
                        }
                        cand[n++] = techList[k];
                    } else {
                        if (((techList[k] >= 0x28 && techList[k] <= 0x2B) || techList[k] == 0x42) && mode == 1) {
                            continue;
                        }
                        cand[n++] = techList[k];
                    }
                }
            }
            if (n == 0) {
                break;
            }
            sel = ((RND_Godo0() >> 8) * n) >> 24;
            tech = cand[sel];
            kind = GLB_DATA->unk116D8[tech].unk1A;
            if (tech == 0x39 || kind == 0 || kind == 1 || kind == 2 || kind == 3 || kind == 5) {
                single = 0;
            } else {
                single = 1;
            }
            c->unkD = 2;
            c->unkE = cand[sel];
            if ((isAlly && mode == 0 && single == 0) || (isAlly && mode == 1 && single == 1) ||
                (!isAlly && mode == 0 && single == 1) || (!isAlly && mode == 1 && single == 0)) {
                t = (((RND_Godo0() >> 8) * 5) >> 24) + 6;
                for (cnt = 6; cnt < 11; cnt++) {
                    if (SentoNaibu_SelectTechTaishoChk(id, t, cand[sel]) == 0) {
                        break;
                    }
                    t++;
                    if (t >= 11) {
                        t = 6;
                    }
                }
            } else if ((isAlly && mode == 0 && single == 1) || (isAlly && mode == 1 && single == 0) ||
                       (!isAlly && mode == 0 && single == 0) || (!isAlly && mode == 1 && single == 1)) {
                t = ((RND_Godo0() >> 8) * 3) >> 24;
                for (cnt = 0; cnt < 3; cnt++) {
                    if (SentoNaibu_SelectTechTaishoChk(id, t, cand[sel]) == 0) {
                        break;
                    }
                    t++;
                    if (t >= 3) {
                        t = 0;
                    }
                }
            }
        setTarget:
            c->unk1[1] = 0xFF;
            c->unk1[0] = t;
            goto done;
        case 3:
            if (mode != 0) {
                break;
            }
            nCharge = SentoNaibu_GetShutokuCharge(id, chargeList);
            for (k = 0; k < nCharge; k++) {
                if (SentoNaibu_ChargeShiyoChk(id, chargeList[k]) == 0) {
                    cand[n++] = chargeList[k];
                }
            }
            if (n == 0) {
                break;
            }
            sel = ((RND_Godo0() >> 8) * n) >> 24;
            charge = cand[sel];
            if (Sento_GetShagekiChk(charge) == 1 || charge >= 0x31) {
                if (!useOrgBone) {
                    n = 0;
                    for (k = 0; k < nBuki; k++) {
                        if (SentoNaibu_ChargeBukiChk(id, bukiList[k], charge) == 0) {
                            cand[n++] = bukiList[k];
                        }
                    }
                    if (n == 0) {
                        break;
                    }
                    sel = ((RND_Godo0() >> 8) * n) >> 24;
                    c->unk10 = cand[sel];
                } else {
                    bone = BLGF_LogicGetOrgBoneChargeWeapon(id);
                    for (k = 0; k < 5; k++) {
                        if (bone->waza[k].waza == charge) {
                            c->unk10 = bone->waza[k].part;
                            break;
                        }
                    }
                }
            } else {
                c->unk10 = 0xFFFF;
            }
            if (isAlly) {
                t = (((RND_Godo0() >> 8) * 5) >> 24) + 6;
                for (cnt = 6; cnt < 11; cnt++) {
                    if (SentoNaibu_SelectChargeTaishoChk(id, t, charge) == 0) {
                        break;
                    }
                    t++;
                    if (t >= 11) {
                        t = 6;
                    }
                }
            } else {
                t = ((RND_Godo0() >> 8) * 3) >> 24;
                for (cnt = 0; cnt < 3; cnt++) {
                    if (SentoNaibu_SelectChargeTaishoChk(id, t, charge) == 0) {
                        break;
                    }
                    t++;
                    if (t >= 3) {
                        t = 0;
                    }
                }
            }
            c->unk1[1] = 0xFF;
            c->unkD = 3;
            c->unkE = charge;
            c->unk1[0] = t;
            goto done;
        case 0:
            c->unk1[0] = 0xFF;
            c->unkD = 0;
            goto done;
        }
    }
done:
    D_005EC4D0[id] = 1;
}
