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
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u32 unk24; s16 usableCharge; s16 chargeKind; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestList; s8 bestTechs; s8 bestCharges; s8 maxWeaponCharge; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
typedef struct BlgLogicPtn { s16 logic; s16 unk2; s16 hpRate; s16 percent; } BlgLogicPtn;
extern BlgManager *BLGV_man;
extern s32 BLGF_PercentTest(s32 range, s32 percent);
extern s32 BLGF_GetTarget(s32 kind);
extern void func_0052C1A8(BlgEnemy *e, s32 target, BlgDecision *d);
extern void func_0052C268(BlgDecision *d, s32 flags);
extern s32 func_0052C478(BlgEnemy *e, s32 waza, s32 target, s32 *outTarget, s32 limit);
/* code */
/* Logic pattern: when some enemy has a bad status, by chance uses a technique of lists 9-10 that cures it on that enemy. */
s32 func_0052A3A8(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *enemies;
    BlgCmd *cmd;
    BlgCmd *found;
    s32 result;
    u32 hits;
    s32 count;
    s32 effect;
    s32 i;
    s32 k;

    found = NULL;
    hits = 0;
    enemies = man->unk158;
    for (i = 0; i < man->unk3; i++) {
        if ((enemies[i].charaJyotai & 0xF000) || (enemies[i].msJyotai & 0xA8540000)) {
            if (!(enemies[i].unk24 & 0xA854F000)) {
                hits++;
            }
        }
    }
    if (hits == 0) {
        return 0;
    }
    if (BLGF_PercentTest(100, ptn->percent) != 1) {
        return 0;
    }
    for (k = 9; k < 11; k++) {
        count = e->techs[k].count;
        for (cmd = e->techs[k].entry, i = 0; i < count; i++, cmd++) {
            if (cmd->f.target < 2) {
                effect = func_0052C478(e, cmd->f.no, 12, &result, -1);
                if (effect != 0) {
                    found = cmd;
                    break;
                }
            }
        }
        if (i == count || hits >= 2) {
            for (cmd = e->techs[k].entry, i = 0; i < count; i++, cmd++) {
                if (cmd->f.target >= 2) {
                    effect = func_0052C478(e, cmd->f.no, 12, &result, -1);
                    if (effect != 0) {
                        break;
                    }
                }
            }
        }
        if (i == count) {
            if (found == NULL) {
                continue;
            }
            cmd = found;
        }
        d->kind = 2;
        d->target = result + 6;
        d->waza = cmd->f.no;
        d->kodo = 3;
        d->unk7 = 3;
        func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
        func_0052C268(d, effect);
        return 1;
    }
    return 0;
}
