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
/* code */
/* Logic pattern: when some enemy's HP rate is low enough, by chance uses a technique of list 11 on the weakest of them. */
s32 func_00529FC0(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *other;
    BlgCmd *entry;
    BlgCmd *cmd;
    BlgCmd *found;
    s32 lowest;
    s32 weakest;
    u32 hits;
    s32 count;
    s32 i;

    lowest = 0x7FFFFFFF;
    hits = 0;
    found = NULL;
    other = man->unk158;
    for (i = 0; i < man->unk3; i++, other++) {
        if (other->hpRate <= ptn->hpRate && !(other->unk24 & 8)) {
            hits++;
            if (other->hpRate < lowest) {
                lowest = other->hpRate;
                weakest = i;
            }
        }
    }
    if (hits == 0) {
        return 0;
    }
    if (BLGF_PercentTest(100, ptn->percent) != 1) {
        return 0;
    }
    cmd = entry = e->techs[11].entry;
    count = e->techs[11].count;
    for (i = 0; i < count; i++, cmd++) {
        if (cmd->f.target < 2) {
            found = cmd;
            break;
        }
    }
    if (i == count || hits >= 2) {
        cmd = entry;
        for (i = 0; i < count; i++, cmd++) {
            if (cmd->f.target >= 2) {
                break;
            }
        }
    }
    if (i == count) {
        if (found == NULL) {
            goto none;
        }
        cmd = found;
    }
    d->kind = 2;
    d->target = weakest + 6;
    d->waza = cmd->f.no;
    d->kodo = 3;
    d->unk7 = 3;
    func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
    func_0052C268(d, 8);
    return 1;
none:
    return 0;
}
