#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
/* code */
/* Finds the technic group that holds command id and returns its category (0-3, 15 = other), -1 if not found. */
s32 BLGF_GetTechnicCategory(BlgEnemy *e, s32 id)
{
    BlgCmd *entry;
    s32 num;
    s32 group;
    s32 i;

    for (group = 0; group < 16; group++) {
        num = e->techs[group].count;
        entry = e->techs[group].entry;
        for (i = 0; i < num; i++, entry++) {
            if (id == entry->f.no) {
                if ((u32)group < 5) {
                    return 0;
                }
                if ((u32)(group - 5) < 4) {
                    return 1;
                }
                if ((u32)(group - 9) < 5) {
                    return 2;
                }
                if (group == 14) {
                    return 3;
                }
                return 15;
            }
        }
    }
    return -1;
}
