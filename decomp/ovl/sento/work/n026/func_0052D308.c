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
extern u16 D_0058FD60[12][6];
extern s32 BLGF_QueryHistoryCharge(BlgEnemy *e, s32 partNo, s32 mode);
extern void BLGF_LogicOrgBoneChargeWeapon(BlgEnemy *e, BlgDecision *d);
extern s32 func_0052D4D0(BlgEnemy *e, BlgCmd *cmd, BlgDecision *d);
extern s32 func_0052D560(s32 wazaNo, s32 slot);
/* code */
/* Revise logic: picks the first charge of revise set `kind` that the enemy has in its charge lists 8-10 and that
 * may be used this turn, and turns the decision into that charge (returns 1), else returns 0. */
s32 func_0052D308(BlgEnemy *e, s32 kind, BlgDecision *d)
{
    BlgCmd *cmd;
    s32 i;
    s32 listNo;
    s32 j;
    s32 count;
    u16 waza;

    if (kind >= 0) {
        for (i = 0; i < 5; i++) {
            waza = D_0058FD60[kind][i + 1];
            if (waza == 0xFFFF) {
                break;
            }
            for (listNo = 8; listNo < 11; listNo++) {
                count = e->charges[listNo].count;
                cmd = e->charges[listNo].entry;
                for (j = 0; j < count; j++, cmd++) {
                    if (waza != cmd->f.no) {
                        continue;
                    }
                    if (func_0052D4D0(e, cmd, d) != 1 || func_0052D560(waza, d->waza) != 1) {
                        return 0;
                    }
                    BLGF_QueryHistoryCharge(e, d->waza, -1);
                    d->kind = 3;
                    d->waza = cmd->f.no;
                    d->kodo = 2;
                    d->unk7 = 7;
                    if (cmd->f.weaponIdx >= 0) {
                        d->unk4 = e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].part;
                        d->unk4 |= e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
                    }
                    BLGF_LogicOrgBoneChargeWeapon(e, d);
                    return 1;
                }
            }
        }
    }
    return 0;
}
