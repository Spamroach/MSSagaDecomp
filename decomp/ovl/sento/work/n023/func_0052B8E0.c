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
extern s32 BLGF_GetTarget(s32 kind);
extern void func_0052C1A8(BlgEnemy *e, s32 target, BlgDecision *d);
/* code */
/* Picks the first charge attack of charge list `list` the enemy can afford with its usable charge and fills a charge decision with it. */
BlgCmd *func_0052B8E0(BlgEnemy *e, s32 list, BlgDecision *d)
{
    s32 count = e->charges[list].count;
    BlgCmd *cmd = e->charges[list].entry;
    s32 i;

    for (i = 0; i < count; i++, cmd++) {
        if (e->usableCharge >= cmd->f.priority) {
            break;
        }
    }
    if (i != count) {
        d->kind = 3;
        d->waza = cmd->f.no;
        d->kodo = 2;
        d->unk7 = 0;
        if (cmd->f.weaponIdx >= 0) {
            d->unk4 = e->charges[list].weapons[cmd->f.weaponIdx].entry[0].part;
            d->unk4 |= e->charges[list].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
        }
        func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk12024[d->waza].unk1B), d);
        return cmd;
    }
    d->kind = 0;
    return NULL;
}
