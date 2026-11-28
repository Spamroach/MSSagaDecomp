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
typedef struct BlgChargeRule { s8 base; s8 step; s8 low; s8 high; } BlgChargeRule;
extern u8 BLGV_save[0xC0];
typedef struct BlgSaveLayout { u8 pad0[0xB8]; s8 chargeBonus[8]; } BlgSaveLayout;
extern BlgChargeRule D_0058FD08[];
extern s32 BLGF_PercentTest(s32 range, s32 percent);
extern s32 BLGF_Rand(s32 min, s32 max);
/* code */
/* Picks how much charge an enemy will use this turn from its charge rule; -1 means it skips charging. */
s32 BLGF_LogicGetUsableCharge(BlgEnemy *e)
{
    BlgChargeRule *rule;
    s32 kind;
    s32 percent;
    s32 high;
    s32 low;
    s32 charge;

    kind = e->unk44;
    if (e->unk45 == 0) {
        return 0;
    }
    if (BLGV_man->turn >= 2) {
        if (kind == 6) {
            kind = 0;
        } else if (kind == 7) {
            kind = 1;
        }
    }
    if (kind == 8 && e->nowCharge >= e->maxWeaponCharge) {
        kind = 0;
    }
    rule = &D_0058FD08[kind];
    e->chargeKind = kind;
    if (e->nowCharge < e->maxCharge) {
        percent = rule->base - e->nowCharge * rule->step;
        percent += ((BlgSaveLayout *)BLGV_save)->chargeBonus[e->id];
        if (percent >= 100) {
            percent = 100;
        }
        if (BLGF_PercentTest(100, percent) == 1) {
            ((BlgSaveLayout *)BLGV_save)->chargeBonus[e->id] = 0;
            return -1;
        }
        ((BlgSaveLayout *)BLGV_save)->chargeBonus[e->id] = percent;
    }
    low = rule->low;
    if (low == 0) {
        return e->nowCharge;
    }
    high = rule->high;
    if (high == 0) {
        high = e->nowCharge;
    } else if (high < 0) {
        high = e->nowCharge - high;
    }
    charge = BLGF_Rand((high - low < 4) ? low : high - 3, high);
    if (e->nowCharge < e->maxCharge) {
        return charge;
    }
    return e->nowCharge;
}
