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
typedef struct BlgOrgBoneWaza { s16 waza; s16 part; } BlgOrgBoneWaza;
typedef struct BlgOrgBoneChgWpn { s16 tekiNo; BlgOrgBoneWaza waza[5]; } BlgOrgBoneChgWpn;
extern BlgOrgBoneChgWpn BLGA_orgbone_chgwpn[41];
/* code */
/* For an original-bone enemy's charge decision: looks up the weapon part its technique uses in
 * BLGA_orgbone_chgwpn and stores it (with the weapon's flag bit 15 if the enemy carries it). */
void BLGF_LogicOrgBoneChargeWeapon(BlgEnemy *e, BlgDecision *d)
{
    BlgOrgBoneChgWpn *tbl;
    BlgWeapon *wpn;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    u32 n;

    if (d->kind == 3) {
        for (n = 0; n < 41; n++) {
            tbl = &BLGA_orgbone_chgwpn[n];
            if (tbl->tekiNo == e->unkA) {
                for (i = 0; i < 5; i++) {
                    if (tbl->waza[i].waza == d->waza) {
                        if (tbl->waza[i].part < 0) {
                            d->unk4 = 0xFFFF;
                            return;
                        }
                        d->unk4 = tbl->waza[i].part;
                        for (k = 0; k < 2; k++) {
                            count = e->weapons[k].count;
                            wpn = e->weapons[k].entry;
                            for (j = 0; j < count; j++, wpn++) {
                                if (d->unk4 == wpn->part) {
                                    d->unk4 |= wpn->flag << 15;
                                    break;
                                }
                            }
                        }
                        return;
                    }
                }
                return;
            }
        }
    }
}
