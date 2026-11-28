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
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 pad7; } BlgDecision;
typedef struct BlgStatSum { s32 hp; s32 charge; s32 kakuto; s32 shageki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgStatSum;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; s8 memLowHp; s8 memLowCharge; s8 memLowKakuto; s8 memLowShageki; s8 memLowSoko; s8 memLowChiryoku; s8 memLowSeishin; s8 memLowHayasa; s8 memTopTechTp; s8 eneLowHp; s8 eneLowCharge; s8 eneLowKakuto; s8 eneLowShageki; s8 eneLowSoko; s8 eneLowChiryoku; s8 eneLowSeishin; s8 eneLowHayasa; s8 eneTopTechTp; s8 eneTopHp; s8 eneTopKakuto; s8 eneTopShageki; s8 eneTopSoko; s8 eneTopChiryoku; s8 eneTopSeishin; s8 eneTopHayasa; s8 eneJyotaiA[5]; s8 eneJyotaiB[4]; u8 pad26[2]; BlgStatSum memAvg; BlgStatSum eneAvg; s32 memKakutoDmg; s32 memShagekiDmg; s32 eneKakutoDmg; s32 eneShagekiDmg; s32 kakutoDmgRate; s32 shagekiDmgRate; s32 dmgRate; s32 hayasaRate; s8 eneFirstA; s8 eneFirstB; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
/* code */
/* Collects battle statistics: which member/enemy has the lowest/highest stats, status slots, side averages and damage/speed ratios. */
void func_00527268(void)
{
    BlgManager *man;
    BlgMember *mem;
    BlgEnemy *ene;
    s32 i;
    s32 flags;
    s32 lowHp, lowCharge, lowKakuto, lowShageki, lowSoko, lowChiryoku, lowSeishin, lowHayasa;
    s32 topTechTp, topHp, topKakuto, topShageki, topSoko, topChiryoku, topSeishin, topHayasa;

    man = BLGV_man;

    lowHp = 0x7FFF;
    lowCharge = lowKakuto = lowShageki = lowSoko = lowChiryoku = lowSeishin = lowHayasa = 0x7FFFFFFF;
    topTechTp = 0;
    man->memTopTechTp = -1;
    for (i = 0; i < man->unk2; i++) {
        mem = &BLGV_man->unkA4[i];
        if (mem->nowHp < lowHp) {
            lowHp = mem->nowHp;
            man->memLowHp = i;
        }
        if (mem->nowCharge < lowCharge) {
            lowCharge = mem->nowCharge;
            man->memLowCharge = i;
        }
        if (mem->kakutoKogeki < lowKakuto) {
            lowKakuto = mem->kakutoKogeki;
            man->memLowKakuto = i;
        }
        if (mem->shagekiKogeki < lowShageki) {
            lowShageki = mem->shagekiKogeki;
            man->memLowShageki = i;
        }
        if (mem->soko < lowSoko) {
            lowSoko = mem->soko;
            man->memLowSoko = i;
        }
        if (mem->chiryoku < lowChiryoku) {
            lowChiryoku = mem->chiryoku;
            man->memLowChiryoku = i;
        }
        if (mem->seishin < lowSeishin) {
            lowSeishin = mem->seishin;
            man->memLowSeishin = i;
        }
        if (mem->hayasa < lowHayasa) {
            lowHayasa = mem->hayasa;
            man->memLowHayasa = i;
        }
        if (topTechTp < mem->maxTechTp) {
            topTechTp = mem->maxTechTp;
            man->memTopTechTp = i;
        }
        man->memAvg.hp += mem->nowHp;
        man->memAvg.charge += mem->nowCharge;
        man->memAvg.kakuto += mem->kakutoKogeki;
        man->memAvg.shageki += mem->shagekiKogeki;
        man->memAvg.soko += mem->soko;
        man->memAvg.chiryoku += mem->chiryoku;
        man->memAvg.seishin += mem->seishin;
        man->memAvg.hayasa += mem->hayasa;
    }

    lowHp = 0x7FFF;
    lowCharge = lowKakuto = lowShageki = lowSoko = lowChiryoku = lowSeishin = lowHayasa = 0x7FFFFFFF;
    topTechTp = topHp = topKakuto = topShageki = topSoko = topChiryoku = topSeishin = topHayasa = 0;
    man->eneTopTechTp = -1;
    man->eneJyotaiA[0] = -1;
    man->eneJyotaiA[1] = -1;
    man->eneJyotaiA[2] = -1;
    man->eneJyotaiA[3] = -1;
    man->eneJyotaiA[4] = -1;
    man->eneJyotaiB[0] = -1;
    man->eneJyotaiB[1] = -1;
    man->eneJyotaiB[2] = -1;
    man->eneJyotaiB[3] = -1;
    man->eneFirstA = -1;
    man->eneFirstB = -1;
    for (i = 0; i < man->unk3; i++) {
        ene = &BLGV_man->unk158[i];
        if (ene->nowHp < lowHp) {
            lowHp = ene->nowHp;
            man->eneLowHp = i;
        }
        if (ene->nowCharge < lowCharge) {
            lowCharge = ene->nowCharge;
            man->eneLowCharge = i;
        }
        if (ene->kakutoKogeki < lowKakuto) {
            lowKakuto = ene->kakutoKogeki;
            man->eneLowKakuto = i;
        }
        if (ene->shagekiKogeki < lowShageki) {
            lowShageki = ene->shagekiKogeki;
            man->eneLowShageki = i;
        }
        if (ene->soko < lowSoko) {
            lowSoko = ene->soko;
            man->eneLowSoko = i;
        }
        if (ene->chiryoku < lowChiryoku) {
            lowChiryoku = ene->chiryoku;
            man->eneLowChiryoku = i;
        }
        if (ene->seishin < lowSeishin) {
            lowSeishin = ene->seishin;
            man->eneLowSeishin = i;
        }
        if (ene->hayasa < lowHayasa) {
            lowHayasa = ene->hayasa;
            man->eneLowHayasa = i;
        }
        if (topTechTp < ene->maxTechTp) {
            topTechTp = ene->maxTechTp;
            man->eneTopTechTp = i;
        }
        if (topHp < ene->nowHp) {
            topHp = ene->nowHp;
            man->eneTopHp = i;
        }
        if (topKakuto < ene->kakutoKogeki) {
            topKakuto = ene->kakutoKogeki;
            man->eneTopKakuto = i;
        }
        if (topShageki < ene->shagekiKogeki) {
            topShageki = ene->shagekiKogeki;
            man->eneTopShageki = i;
        }
        if (topSoko < ene->soko) {
            topSoko = ene->soko;
            man->eneTopSoko = i;
        }
        if (topChiryoku < ene->chiryoku) {
            topChiryoku = ene->chiryoku;
            man->eneTopChiryoku = i;
        }
        if (topSeishin < ene->seishin) {
            topSeishin = ene->seishin;
            man->eneTopSeishin = i;
        }
        if (topHayasa < ene->hayasa) {
            topHayasa = ene->hayasa;
            man->eneTopHayasa = i;
        }
        flags = ene->msJyotai & 0xF000;
        if (flags != 0) {
            if (man->eneJyotaiA[0] < 0 && flags == 0x8000) {
                man->eneJyotaiA[0] = i;
            } else if (man->eneJyotaiA[1] < 0 && flags == 0x4000) {
                man->eneJyotaiA[1] = i;
            } else if (man->eneJyotaiA[2] < 0 && flags == 0x2000) {
                man->eneJyotaiA[2] = i;
            } else if (man->eneJyotaiA[3] < 0 && flags == 0x1000) {
                man->eneJyotaiA[3] = i;
            } else if (man->eneJyotaiA[4] < 0) {
                man->eneJyotaiA[4] = i;
            }
        }
        flags = ene->msJyotai & 0xA8000000;
        if (flags != 0) {
            if (man->eneJyotaiB[0] < 0 && flags == 0x80000000) {
                man->eneJyotaiB[0] = i;
            } else if (man->eneJyotaiB[1] < 0 && flags == 0x20000000) {
                man->eneJyotaiB[1] = i;
            } else if (man->eneJyotaiB[2] < 0 && (flags & 0x08000000)) {
                man->eneJyotaiB[2] = i;
            } else if (man->eneJyotaiB[3] < 0) {
                man->eneJyotaiB[3] = i;
            }
        }
        man->eneAvg.hp += ene->nowHp;
        man->eneAvg.charge += ene->nowCharge;
        man->eneAvg.kakuto += ene->kakutoKogeki;
        man->eneAvg.shageki += ene->shagekiKogeki;
        man->eneAvg.soko += ene->soko;
        man->eneAvg.chiryoku += ene->chiryoku;
        man->eneAvg.seishin += ene->seishin;
        man->eneAvg.hayasa += ene->hayasa;
        if (man->eneFirstA < 0 && ene->unk45 == 1 && ene->unk46 != 7) {
            man->eneFirstA = i;
        }
        if (man->eneFirstB < 0 && ene->unk45 == 3 && ene->maxTechTp != 0) {
            man->eneFirstB = i;
        }
    }

    man->memAvg.hp /= man->unk2;
    man->memAvg.charge /= man->unk2;
    man->memAvg.kakuto /= man->unk2;
    man->memAvg.shageki /= man->unk2;
    man->memAvg.soko /= man->unk2;
    man->memAvg.chiryoku /= man->unk2;
    man->memAvg.seishin /= man->unk2;
    man->memAvg.hayasa /= man->unk2;
    man->eneAvg.hp /= man->unk3;
    man->eneAvg.charge /= man->unk3;
    man->eneAvg.kakuto /= man->unk3;
    man->eneAvg.shageki /= man->unk3;
    man->eneAvg.soko /= man->unk3;
    man->eneAvg.chiryoku /= man->unk3;
    man->eneAvg.seishin /= man->unk3;
    man->eneAvg.hayasa /= man->unk3;

    man->memKakutoDmg = man->memAvg.kakuto - man->eneAvg.soko;
    if (man->memKakutoDmg < 0) {
        man->memKakutoDmg = 0;
    }
    man->memShagekiDmg = man->memAvg.shageki - man->eneAvg.soko;
    if (man->memShagekiDmg < 0) {
        man->memShagekiDmg = 0;
    }
    man->eneKakutoDmg = man->eneAvg.kakuto - man->memAvg.soko;
    if (man->eneKakutoDmg < 0) {
        man->eneKakutoDmg = 0;
    }
    man->eneShagekiDmg = man->eneAvg.shageki - man->memAvg.soko;
    if (man->eneShagekiDmg < 0) {
        man->eneShagekiDmg = 0;
    }
    if (man->memKakutoDmg != 0) {
        man->kakutoDmgRate = man->eneKakutoDmg * 100 / man->memKakutoDmg;
    }
    if (man->memShagekiDmg != 0) {
        man->shagekiDmgRate = man->eneShagekiDmg * 100 / man->memShagekiDmg;
    }
    man->dmgRate = (man->kakutoDmgRate + man->shagekiDmgRate) / 2;
    if (man->memAvg.hayasa != 0) {
        man->hayasaRate = man->eneAvg.hayasa * 100 / man->memAvg.hayasa;
    }
}
