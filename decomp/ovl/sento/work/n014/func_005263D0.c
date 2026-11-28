#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; u8 pad80[0x1A14]; s8 bestList; u8 pad1A95[2]; s8 maxWeaponCharge; } BlgEnemy;
extern s32 BLGF_QueryWeapon(s32 type);
extern void BLGF_InsSortS8(s8 *keys, s8 *values, s8 count, s32 order);
extern s32 BLGF_Rand(s32 min, s32 max);
/* code */
/* Builds an enemy's melee/ranged weapon lists from its MS parts (usable with its charge), shuffles equal-cost ones and picks the list with the dearest weapon. */
void func_005263D0(BlgEnemy *e, s32 msNo)
{
    s32 saved[6];
    s8 keys[6];
    s8 order[6];
    BlgWeaponList *list;
    BlgWeapon *entry;
    u16 weaponNo;
    s32 i;
    s32 j;
    s32 n;
    s32 r;
    s32 type;
    s8 tmp;
    u16 part;
    s32 best;
    s32 bestList;

    for (i = 0; i < 6; i++) {
        part = GLB_DATA->unk1BAE8[msNo].unk22[i].part;
        if (part == 0xFFFF) {
            continue;
        }
        type = -1;
        if (!(GLB_DATA->unk22FC[part].unk1F & 1)) {
            continue;
        }
        weaponNo = GLB_DATA->unk22FC[part].unk20;
        r = BLGF_QueryWeapon(GLB_DATA->unkBFA8[weaponNo].unkF);
        if (r >= 0) {
            if (r == 0) {
                type = 0;
            } else {
                type = 1;
            }
        }
        if (type < 0) {
            continue;
        }
        if (e->maxWeaponCharge < GLB_DATA->unkBFA8[weaponNo].unk0) {
            e->maxWeaponCharge = GLB_DATA->unkBFA8[weaponNo].unk0;
        }
        if (e->nowCharge < GLB_DATA->unkBFA8[weaponNo].unk0) {
            continue;
        }
        list = &e->weapons[type];
        if (list->count < 6) {
            list->entry[list->count].part = part;
            list->entry[list->count].charge = GLB_DATA->unkBFA8[weaponNo].unk0;
            list->entry[list->count].flag = 0;
            if (GLB_DATA->unk1BAE8[msNo].unk22[i].type == 4) {
                list->entry[list->count].flag = 1;
            }
            list->count++;
        }
    }

    bestList = -1;
    best = -1;
    for (i = 0; i < 2; i++) {
        list = &e->weapons[i];
        entry = list->entry;
        if (list->count == 0) {
            continue;
        }
        for (j = 0; j < list->count; j++) {
            keys[j] = entry[j].charge;
            order[j] = j;
            saved[j] = *(s32 *)&entry[j];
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
            *(s32 *)&entry[j] = saved[order[j]];
        }
        if (best < entry[0].charge) {
            best = entry[0].charge;
            bestList = i;
        }
    }
    e->bestList = bestList;
}
