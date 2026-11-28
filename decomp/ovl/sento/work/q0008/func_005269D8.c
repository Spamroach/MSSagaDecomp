#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgWeapon { u32 part : 16; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestList; s8 bestTechs; s8 bestCharges; s8 maxWeaponCharge; } BlgEnemy;
extern s32 SentoNaibu_ChargeCmdChk(u8 id);
extern s32 SentoNaibu_ChargeShiyoChk(u8 id, u16 chargeNo);
extern s32 SentoNaibu_ChargeBukiChk(u8 id, u16 bukiNo, u16 chargeNo);
extern s32 BLGF_QueryHistoryCharge(BlgEnemy *e, s32 partNo, s32 mode);
extern s32 func_00526FB8(s32 chargeNo, s32 *effectKind, s32 *weaponList);
extern s32 BLGF_GetTarget(s32 kind);
extern void BLGF_InsSortS8(s8 *keys, s8 *values, s8 count, s32 order);
extern s32 BLGF_Rand(s32 min, s32 max);
/* code */
/* Builds an enemy's charge-skill lists by category (with the weapon to use for each), shuffles equal-priority ones and picks the best list. */
void func_005269D8(BlgEnemy *e, s32 msNo)
{
    BlgCmd saved[14];
    s8 keys[14];
    s8 order[14];
    u8 flag;
    s32 r;
    s32 kind;
    s32 wtype;
    s32 best;
    s32 charge;
    s32 n;
    s32 weapon;
    s32 bestList;
    s32 i;
    s32 j;
    s32 k;
    BlgCmd *cmd;
    BlgChargeList *list;
    s8 tmp;
    s32 effect;
    BlgWeaponList *wlist;
    u16 part;
    s32 noWeapon; /* -1: the skill has no usable weapon list */

    if (SentoNaibu_ChargeCmdChk(e->id + 6) < 0) {
        return;
    }
    for (i = 0; i < 14; i++) {
        charge = GLB_DATA->unk144C8[msNo].unk54[i];
        if (charge == 0xFFFF) {
            continue;
        }
        if (BLGF_QueryHistoryCharge(e, charge, 0) == 1) {
            continue;
        }
        if (e->maxWeaponCharge < GLB_DATA->unk12024[charge].unk18) {
            e->maxWeaponCharge = GLB_DATA->unk12024[charge].unk18;
        }
        if (SentoNaibu_ChargeShiyoChk(e->id + 6, charge) < 0) {
            continue;
        }
        effect = 0xFF;
        kind = func_00526FB8(charge, &effect, &weapon);
        if (kind < 0) {
            continue;
        }
        list = &e->charges[kind];
        if (list->count < 14) {
            cmd = &list->entry[list->count];
            wlist = &list->weapons[list->count];
            cmd->f.no = charge;
            cmd->f.priority = GLB_DATA->unk12024[charge].unk18;
            cmd->f.target = BLGF_GetTarget(GLB_DATA->unk12024[charge].unk1B);
            cmd->f.effect = effect;
            cmd->f.weaponIdx = list->count;
            if (weapon >= 0 && e->weapons[weapon].count == 0) {
                noWeapon = -1;
                weapon = noWeapon;
            }
            wtype = weapon;
            cmd->f.weaponList = wtype;
            if (wtype >= 0) {
                if (wlist->count < 6) {
                    part = e->weapons[wtype].entry[0].part;
                    k = 0;
                    if (wtype == 1) {
                        /* ranged: the first weapon this charge skill can be used with */
                        while (k < e->weapons[wtype].count) {
                            part = e->weapons[wtype].entry[k].part;
                            if (SentoNaibu_ChargeBukiChk(e->id + 6, part, charge) == 0) {
                                break;
                            }
                            k++;
                        }
                        if (k == e->weapons[wtype].count) {
                            k = 0;
                            part = e->weapons[wtype].entry[0].part;
                        }
                    }
                    flag = e->weapons[wtype].entry[k].flag;
                    wlist->entry[wlist->count].part = part;
                    wlist->entry[wlist->count].charge = 0;
                    wlist->entry[wlist->count].flag = flag;
                    wlist->count++;
                }
            } else {
                noWeapon = -1;
                cmd->f.weaponIdx = noWeapon;
            }
            list->count++;
        }
    }

    bestList = -1;
    best = -1;
    for (i = 0; i < 11; i++) {
        list = &e->charges[i];
        if (list->count == 0) {
            continue;
        }
        cmd = list->entry;
        for (j = 0; j < list->count; j++) {
            keys[j] = cmd[j].f.priority;
            order[j] = j;
            saved[j].w[0] = cmd[j].w[0];
            saved[j].w[1] = cmd[j].w[1];
        }
        BLGF_InsSortS8(keys, order, list->count, 0);
        for (n = 1; n < list->count && keys[0] == keys[n]; n++) {
        }
        for (j = 0; j < n; j++) {
            r = BLGF_Rand(0, n - 1);
            tmp = order[r];
            order[r] = order[j];
            order[j] = tmp;
        }
        for (j = 0; j < list->count; j++) {
            cmd[j].w[0] = saved[order[j]].w[0];
            cmd[j].w[1] = saved[order[j]].w[1];
        }
        if (best < cmd[0].f.priority) {
            best = cmd[0].f.priority;
            bestList = i;
        }
    }
    e->bestCharges = bestList;
}
