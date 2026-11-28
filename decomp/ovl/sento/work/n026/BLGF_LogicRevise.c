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
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
extern s32 func_0052D308(BlgEnemy *e, s32 kind, BlgDecision *d);
extern s32 func_0052B148(BlgEnemy *e, BlgDecision *d);
/* code */
/* Revise logic: depending on how many members/enemies are in bad states (counts at 0x8D..0x9D, as signed bytes),
 * picks a revise charge set for the enemy, then the general set and set 11; failing all of those, a charge decision
 * the enemy has in lists 8-10 is handed to func_0052B148. Returns 1 when the decision was revised. */
s32 BLGF_LogicRevise(BlgEnemy *e, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgCmd *cmd;
    s32 kind = -1;
    s32 tryAll = 1;
    s32 listNo;
    s32 count;
    s32 j;

    if ((s8)man->unk8D >= 2) {
        kind = 1;
        if ((s8)man->unk97 < 2) {
            if ((man->unk98 >> e->no) & 1) {
                kind = 0;
            }
        }
    } else if ((s8)man->unk91 >= 2) {
        kind = 3;
        if ((s8)man->unk9B < 2) {
            if ((man->unk9C >> e->no) & 1) {
                kind = 2;
            }
        }
    } else if ((s8)man->unk93 >= 2) {
        kind = 5;
        if ((s8)man->unk9D < 2) {
            if ((man->unk9E >> e->no) & 1) {
                kind = 4;
            }
        }
    } else if ((s8)man->unk8F >= 2) {
        kind = 7;
        if ((s8)man->unk99 < 2) {
            if ((man->unk9A >> e->no) & 1) {
                kind = 6;
            }
        }
    } else {
        tryAll = 0;
        if ((s8)man->unk9B >= 2) {
            kind = 8;
        } else if ((s8)man->unk9D >= 2) {
            kind = 9;
        } else if ((s8)man->unk99 >= 2) {
            kind = 10;
        }
    }
    if (func_0052D308(e, kind, d) == 1) {
        return 1;
    }
    if (tryAll) {
        kind = -1;
        if ((s8)man->unk9B >= 2) {
            kind = 8;
        } else if ((s8)man->unk9D >= 2) {
            kind = 9;
        } else if ((s8)man->unk99 >= 2) {
            kind = 10;
        }
        if (func_0052D308(e, kind, d) == 1) {
            return 1;
        }
    }
    if ((s8)man->unk95 > 0 && man->unk96 != (1 << e->no)) {
        if (func_0052D308(e, 11, d) == 1) {
            return 1;
        }
    }
    if (d->kind == 3) {
        for (listNo = 8; listNo < 11; listNo++) {
            count = e->charges[listNo].count;
            cmd = e->charges[listNo].entry;
            for (j = 0; j < count; j++, cmd++) {
                if (d->waza == cmd->f.no) {
                    e->unk47 = 7;
                    return func_0052B148(e, d) == 1;
                }
            }
        }
    }
    return 0;
}
