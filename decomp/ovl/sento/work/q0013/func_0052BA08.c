#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u32 unk20; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u32 unk24; s16 usableCharge; u8 pad2A[2]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestList; s8 bestTechs; s8 bestCharges; s8 maxWeaponCharge; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgStatSum { s32 hp; s32 charge; s32 kakuto; s32 shageki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgStatSum;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; s8 memLowHp; s8 memLowCharge; s8 memLowKakuto; s8 memLowShageki; s8 memLowSoko; s8 memLowChiryoku; s8 memLowSeishin; s8 memLowHayasa; s8 memTopTechTp; s8 eneLowHp; s8 eneLowCharge; s8 eneLowKakuto; s8 eneLowShageki; s8 eneLowSoko; s8 eneLowChiryoku; s8 eneLowSeishin; s8 eneLowHayasa; s8 eneTopTechTp; s8 eneTopHp; s8 eneTopKakuto; s8 eneTopShageki; s8 eneTopSoko; s8 eneTopChiryoku; s8 eneTopSeishin; s8 eneTopHayasa; s8 eneJyotaiA[5]; s8 eneJyotaiB[4]; u8 pad26[2]; BlgStatSum memAvg; BlgStatSum eneAvg; s32 memKakutoDmg; s32 memShagekiDmg; s32 eneKakutoDmg; s32 eneShagekiDmg; s32 kakutoDmgRate; s32 shagekiDmgRate; s32 dmgRate; s32 hayasaRate; s8 eneFirstA; s8 eneFirstB; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
extern void BLGF_InsSortS32(s32 *keys, s32 *values, s32 count, s32 order);
extern s32 BLGF_GetTechnicCategory(BlgEnemy *e, s32 id);
extern s32 BLGF_GetTarget(s32 kind);
extern s32 func_0052C478(BlgEnemy *e, s32 waza, s32 target, s32 *out, s32 limit);
extern void func_0052C1A8(BlgEnemy *e, s32 target, BlgDecision *d);
extern void func_0052C268(BlgDecision *d, s32 flags);
/* code */
/* Picks the first usable technique of technique list `list` (non-self ones first; group techniques try the enemies in sort order) and fills a technique decision with it. */
BlgCmd *func_0052BA08(BlgEnemy *e, s32 list, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *ene = man->unk158;
    s32 keys[5];
    s32 ids[5];
    s32 count = e->techs[list].count;
    BlgCmd *cmd;
    s32 *id;
    s32 target;
    s32 hit;
    s32 i;
    s32 j;

    if (count != 0) {
        for (i = 0; i < man->unk3; i++, ene++) {
            keys[i] = ene->unk45;
            ids[i] = ene->no;
        }
        BLGF_InsSortS32(keys, ids, man->unk3, 1);

        cmd = e->techs[list].entry;
        for (i = 0; i < count; i++, cmd++) {
            if (cmd->f.target == 1) {
                continue;
            }
            if (BLGF_GetTechnicCategory(e, cmd->f.no) == 0) {
                target = d->target;
                hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                if (hit != 0) {
                    break;
                }
            } else {
                id = ids;
                for (j = 0; j < man->unk3; id++, j++) {
                    target = *id + 6;
                    hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                    if (hit != 0) {
                        break;
                    }
                }
                if (j != man->unk3) {
                    break;
                }
            }
        }
        if (i == count) {
            cmd = e->techs[list].entry;
            for (i = 0; i < count; i++, cmd++) {
                if (cmd->f.target != 1) {
                    continue;
                }
                if (BLGF_GetTechnicCategory(e, cmd->f.no) == 0) {
                    target = d->target;
                    hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                    if (hit != 0) {
                        break;
                    }
                } else {
                    id = ids;
                    for (j = 0; j < man->unk3; id++, j++) {
                        target = *id + 6;
                        hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                        if (hit != 0) {
                            break;
                        }
                    }
                    if (j != man->unk3) {
                        break;
                    }
                }
            }
        }
        if (i != count) {
            d->target = target;
            d->kind = 2;
            d->waza = cmd->f.no;
            d->kodo = 3;
            d->unk7 = 4;
            if (list >= 2) {
                if (list >= 5) {
                    if (list == 13) {
                        d->unk7 = 3;
                    }
                } else {
                    d->unk7 = 5;
                }
            }

            func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
            func_0052C268(d, hit);
            return cmd;
        }
    }
    d->kind = 0;
    return NULL;
}
