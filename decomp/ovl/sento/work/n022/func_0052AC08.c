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
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u32 unk24; s16 usableCharge; u8 pad2A[2]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgLogicPtn { s16 logic; s16 unk2; s16 hpRate; s16 percent; } BlgLogicPtn;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
extern u8 D_0058FD40[][4];
extern s32 (*D_00593538[])(BlgEnemy *e, BlgDecision *d);
extern void BLGF_InsSortS8(s8 *keys, s8 *values, s8 count, s32 order);
extern s32 BLGF_PercentTest(s32 range, s32 percent);
extern s32 BLGF_LogicCharge(BlgEnemy *e, BlgDecision *d);
extern s32 func_0052AE18(BlgEnemy *e, BlgDecision *d);
extern s32 func_0052AFB0(BlgEnemy *e, BlgDecision *d);
extern s32 func_0052B480(BlgEnemy *e, BlgDecision *d);
/* code */
/* Logic pattern: tries the four sub-logics in order of the enemy kind's chances (relaxing the chance range each round), then a kind-specific fallback, then charging; always decides. */
s32 func_0052AC08(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    s8 chance[4];
    s8 logic[4];
    s32 range;
    s32 round;
    s32 i;
    s32 no;
    s32 hit;

    for (no = 0; no < 4; no++) {
        chance[no] = D_0058FD40[e->unk47][no];
        logic[no] = no;
    }
    BLGF_InsSortS8(chance, logic, 4, 0);
    for (round = 0; round < 4; round++) {
        range = 100 - round * 10;
        if (range < logic[0]) { /* (sic) compares with the first logic number, not its chance */
            range = logic[0];
        }
        for (i = 0; i < 4; i++) {
            no = logic[i];
            hit = BLGF_PercentTest(range, chance[i]);
            if (hit == 1 && D_00593538[no](e, d) == hit) {
                break;
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    if (BLGF_PercentTest(100, 50) == 1) {
        switch (e->unk47) {
        case 0:
        case 7:
            if (func_0052AFB0(e, d) == 0) {
                func_0052AE18(e, d);
            }
            break;
        case 1:
        case 4:
            func_0052AE18(e, d);
            break;
        case 2:
        case 5:
            func_0052AFB0(e, d);
            break;
        case 3:
        case 6:
            func_0052B480(e, d);
            break;
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    BLGF_LogicCharge(e, d);
    return 1;
}
