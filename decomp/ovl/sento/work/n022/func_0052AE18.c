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
extern void func_0052C048(BlgEnemy *e, s32 kind, BlgDecision *d);
extern BlgWeapon *func_0052B770(BlgEnemy *e, s32 list, BlgDecision *d);
extern BlgCmd *func_0052B8E0(BlgEnemy *e, s32 list, BlgDecision *d);
/* code */
/* Fallback decision: tries technique lists 2/0 (then 3/0 for kind-7 enemies) first, then weapon list 0; returns 1 once a decision was made. */
s32 func_0052AE18(BlgEnemy *e, BlgDecision *d)
{
    s32 order[2] = { 1, 0 };
    u32 i;
    u32 k;

    func_0052C048(e, e->unk46, d);
    for (i = 0; i < 2; i++) {
        if (order[i] == 0) {
            if (e->unk47 == 7) {
                continue;
            }
            func_0052B770(e, 0, d);
        } else if (order[i] == 1) {
            s32 lists[2] = { 2, 0 };

            for (k = 0; k < 2; k++) {
                if (func_0052B8E0(e, lists[k], d) != NULL) {
                    break;
                }
            }
            if (e->unk47 == 7 && d->kind == 0) {
                s32 lists2[2] = { 3, 0 };

                for (k = 0; k < 2; k++) {
                    if (func_0052B8E0(e, lists2[k], d) != NULL) {
                        break;
                    }
                }
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    return 0;
}
