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
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u32 unk24; s16 usableCharge; u8 pad2A[2]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgStatSum { s32 hp; s32 charge; s32 kakuto; s32 shageki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgStatSum;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; s8 memLowHp; s8 memLowCharge; s8 memLowKakuto; s8 memLowShageki; s8 memLowSoko; s8 memLowChiryoku; s8 memLowSeishin; s8 memLowHayasa; s8 memTopTechTp; s8 eneLowHp; s8 eneLowCharge; s8 eneLowKakuto; s8 eneLowShageki; s8 eneLowSoko; s8 eneLowChiryoku; s8 eneLowSeishin; s8 eneLowHayasa; s8 eneTopTechTp; s8 eneTopHp; s8 eneTopKakuto; s8 eneTopShageki; s8 eneTopSoko; s8 eneTopChiryoku; s8 eneTopSeishin; s8 eneTopHayasa; s8 eneJyotaiA[5]; s8 eneJyotaiB[4]; u8 pad26[2]; BlgStatSum memAvg; BlgStatSum eneAvg; s32 memKakutoDmg; s32 memShagekiDmg; s32 eneKakutoDmg; s32 eneShagekiDmg; s32 kakutoDmgRate; s32 shagekiDmgRate; s32 dmgRate; s32 hayasaRate; s8 eneFirstA; s8 eneFirstB; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
extern s32 BLGF_Rand(s32 min, s32 max);
extern s32 func_0052C110(BlgEnemy *e);
/* code */
/* Sets the decision's target from the logic's target kind: a random member, a member with the lowest/highest stat, a member another enemy targets, or the enemy itself. */
void func_0052C048(BlgEnemy *e, s32 kind, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    s32 target = 14;

    switch (kind) {
    case 0:
        target = BLGF_Rand(0, man->unk2 - 1);
        break;
    case 1:
        target = man->memLowHp;
        break;
    case 2:
        target = man->memLowSoko;
        break;
    case 3:
        target = man->memLowChiryoku;
        break;
    case 4:
        target = man->memLowSeishin;
        break;
    case 5:
        target = man->memLowKakuto;
        break;
    case 6:
        if (man->memTopTechTp >= 0) {
            target = man->memTopTechTp;
        } else {
            target = BLGF_Rand(0, man->unk2 - 1);
        }
        break;
    case 7:
        target = func_0052C110(e);
        break;
    case 8:
        target = e->no + 6;
        break;
    }
    d->target = target;
}
