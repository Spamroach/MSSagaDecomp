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
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
typedef struct BlgEffectMask { s32 effect; u32 mask; } BlgEffectMask;
extern BlgEffectMask D_005933D0[];
/* code */
/* Finds the charge command `waza` in the enemy's charge lists; for one in list 6 whose effect is in the
 * D_005933D0 table, returns its status mask if the target (any enemy for kind 12) does not have that
 * status yet, and stores the target in *outTarget. Returns 0 otherwise. */
s32 func_0052CCF8(BlgEnemy *e, s32 waza, s32 kind, s32 *outTarget)
{
    BlgEnemy *enemies = BLGV_man->unk158;
    s32 count;
    BlgCmd *cmd;
    BlgEffectMask *p;
    BlgEnemy *en;
    u32 result;
    s32 target;
    s32 c;
    s32 j;

    if (kind == 14) {
        return 0;
    }
    result = 0;
    target = kind;
    if (kind >= 6) {
        target = kind - 6;
    }
    if (outTarget != NULL) {
        *outTarget = -1;
    }
    for (c = 0; c < 11; c++) {
        count = e->charges[c].count;
        cmd = e->charges[c].entry;
        for (j = 0; j < count; j++, cmd++) {
            if (waza == cmd->f.no) {
                break;
            }
        }
        if (j == count) {
            continue;
        }
        if (c == 6) {
            for (p = D_005933D0; p->effect != -1; p++) {
                if (cmd->f.effect == p->effect) {
                    if (kind == 12) {
                        for (j = 0; j < BLGV_man->unk3; j++) {
                            if (!(enemies[j].unk24 & p->mask) && !(enemies[j].msJyotai & p->mask)) {
                                result = p->mask;
                                target = j;
                                break;
                            }
                        }
                    } else {
                        en = &enemies[target];
                        if (!(en->unk24 & p->mask) && !(en->msJyotai & p->mask)) {
                            result = p->mask;
                        }
                    }
                    break;
                }
            }
        }
        break;
    }
    if (outTarget != NULL && result != 0) {
        *outTarget = target;
    }
    return result;
}
