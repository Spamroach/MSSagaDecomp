#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestList; s8 bestTechs; s8 bestCharges; s8 maxWeaponCharge; } BlgEnemy;
extern s32 SentoNaibu_TechCmdChk(u8 id);
extern s32 SentoNaibu_TechShiyoChk(u8 id, u16 techNo);
extern s32 func_00526E78(s32 techNo, s32 *effectKind);
extern s32 BLGF_GetTarget(s32 kind);
extern void BLGF_InsSortS8(s8 *keys, s8 *values, s8 count, s32 order);
extern s32 BLGF_Rand(s32 min, s32 max);
/* code */
/* Builds an enemy's technique lists by category from its MS's learned techniques, sorts/shuffles them and picks the list with the best priority. */
void func_005266F8(BlgEnemy *e, s32 msNo)
{
    BlgCmd saved[8];
    s8 keys[8];
    s8 order[8];
    BlgTechList *list;
    BlgCmd *cmd;
    s32 i;
    s32 j;
    s32 n;
    s32 r;
    s32 kind;
    s32 effect;
    s8 tmp;
    s32 tech;
    s32 best;
    s32 bestList;

    if (SentoNaibu_TechCmdChk(e->id + 6) < 0) {
        return;
    }
    for (i = 0; i < 28; i++) {
        tech = GLB_DATA->unk144C8[msNo].unk1C[i];
        if (tech == 0xFFFF) {
            continue;
        }
        if (SentoNaibu_TechShiyoChk(e->id + 6, tech) < 0) {
            continue;
        }
        effect = 0xFF;
        kind = func_00526E78(tech, &effect);
        if (kind < 0) {
            continue;
        }
        list = &e->techs[kind];
        if (list->count < 8) {
            cmd = &list->entry[list->count];
            cmd->f.no = tech;
            cmd->f.priority = GLB_DATA->unk116D8[tech].unk18;
            cmd->f.target = BLGF_GetTarget(GLB_DATA->unk116D8[tech].unk1B);
            cmd->f.effect = effect;
            list->count++;
        }
    }

    bestList = -1;
    best = -1;
    for (i = 0; i < 16; i++) {
        list = &e->techs[i];
        cmd = list->entry;
        if (list->count == 0) {
            continue;
        }
        for (j = 0; j < list->count; j++) {
            keys[j] = cmd[j].f.priority;
            order[j] = j;
            saved[j].w[0] = cmd[j].w[0];
            saved[j].w[1] = cmd[j].w[1];
        }
        BLGF_InsSortS8(keys, order, list->count, 0);
        n = list->count;
        if (i < 9 || i > 13) {
            for (j = 0; j < n; j++) {
                r = BLGF_Rand(0, n - 1);
                tmp = order[r];
                order[r] = order[j];
                order[j] = tmp;
            }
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
    e->bestTechs = bestList;
}
