#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[4]; s16 usableCharge; u8 pad2A[2]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
extern s32 BLGF_Rand(s32 min, s32 max);
extern s32 func_0052AE18(BlgEnemy *e, BlgDecision *d);
extern s32 func_0052AFB0(BlgEnemy *e, BlgDecision *d);
extern BlgCmd *func_0052B830(BlgEnemy *e, s32 list, BlgDecision *d);
extern BlgCmd *func_0052B8E0(BlgEnemy *e, s32 list, BlgDecision *d);
extern BlgCmd *func_0052BA08(BlgEnemy *e, s32 list, BlgDecision *d);
extern void func_0052C048(BlgEnemy *e, s32 kind, BlgDecision *d);
/* code */
/* Prepares the decision for the enemy's logic kind (func_0052C048), then tries technique, weapon and charge lists in random order until one yields a decision; returns 1 if one was found. */
s32 func_0052B480(BlgEnemy *e, BlgDecision *d)
{
    s32 order[3] = { 0, 1, 2 };
    u32 i;
    u32 j;
    s32 r;
    s32 tmp;

    func_0052C048(e, e->unk46, d);
    for (i = 0; i < 3; i++) {
        r = BLGF_Rand(0, 2);
        tmp = order[r];
        order[r] = order[i];
        order[i] = tmp;
    }
    for (i = 0; i < 3; i++) {
        if (order[i] == 0) {
            s32 lists[2] = { 0, 1 };

            for (j = 0; j < 2; j++) {
                r = BLGF_Rand(0, 1);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 2; j++) {
                if (func_0052B830(e, lists[j], d)) {
                    break;
                }
            }
        } else if (order[i] == 1) {
            s32 lists[3] = { 2, 3, 4 };

            for (j = 0; j < 3; j++) {
                r = BLGF_Rand(0, 2);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 3; j++) {
                if (func_0052BA08(e, lists[j], d)) {
                    break;
                }
            }
        } else if (order[i] == 2) {
            s32 lists[1] = { 4 };

            if (e->unk47 == 6) {
                continue;
            }
            for (j = 0; j < 1; j++) {
                r = BLGF_Rand(0, 0);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 1; j++) {
                if (func_0052B8E0(e, lists[j], d)) {
                    break;
                }
            }
            if (e->unk47 == 7 && d->kind == 0 && func_0052AFB0(e, d) == 0) {
                func_0052AE18(e, d);
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    return 0;
}
