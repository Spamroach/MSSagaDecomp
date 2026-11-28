#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; u8 pad80[0x1A14]; s8 bestList; u8 pad1A95[2]; s8 maxWeaponCharge; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 pad7; } BlgDecision;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
extern BlgManager *BLGV_man;
extern void SK_TurnUserMake(u8 *order, SentoComd *cmd);
extern s32 func_00527E60(s32 partNo);
extern s32 BLGF_QueryWeapon(s32 kind);
extern s32 BLGF_QueryBullet(s32 kind);
extern u8 func_005289B8(s32 id);
/* code */
/* Collects the turn's statistics for the battle logic: which party members attack with which weapon
 * classes and at which enemies, which enemies attack with melee weapons, and each enemy's decision. */
void func_005282A0(SentoComd *cmd)
{
    BlgManager *man = BLGV_man;
    u8 order[16];
    SentoComd *c;
    SentoComd *tekiCmd;
    BlgMember *m;
    BlgEnemy *e;
    BlgDecision *d;
    s32 weapon;
    s32 type;
    s32 i;
    s32 j;
    s32 n;
    s32 mikata;
    s32 teki;

    i = 0;
    SK_TurnUserMake(order, cmd);
    n = 0;
    if (order[0] != 0xFF) {
        do {
            if (order[i] < 6 && n < 3) {
                m = BLGV_man->unkA4;
                for (j = 0; j < man->unk2; j++, m++) {
                    if (m->id == order[i]) {
                        man->unk9F[n++] = m->no;
                    }
                }
            }
            i++;
        } while (i < 11 && order[i] != 0xFF);
    }

    m = BLGV_man->unkA4;
    for (i = 0; i < man->unk2; i++, m++) {
        c = &cmd[m->id];
        if (c->unkD == 1) {
            weapon = GLB_DATA->unk22FC[c->unkE & 0x7FFF].unk20;
        } else if (c->unkD == 3 && c->unk10 != 0xFFFF && func_00527E60(c->unkE) != 2) {
            weapon = GLB_DATA->unk22FC[c->unk10 & 0x7FFF].unk20;
        } else {
            continue;
        }
        type = BLGF_QueryWeapon(GLB_DATA->unkBFA8[weapon].unkF);
        if (type == 0) {
            man->unk8D++;
            man->unk8E |= 1 << m->no;
            for (j = 0; c->unk1[j] != 0xFF; j++) {
                if (c->unk1[j] - 6 >= 0 && !((man->unk98 >> func_005289B8(c->unk1[j])) & 1)) {
                    man->unk97++;
                    man->unk98 |= 1 << func_005289B8(c->unk1[j]);
                }
            }
        } else if (type == 1) {
            man->unk8F++;
            man->unk90 |= 1 << m->no;
            for (j = 0; c->unk1[j] != 0xFF; j++) {
                if (c->unk1[j] - 6 >= 0 && !((man->unk9A >> func_005289B8(c->unk1[j])) & 1)) {
                    man->unk99++;
                    man->unk9A |= 1 << func_005289B8(c->unk1[j]);
                }
            }
            type = BLGF_QueryBullet(GLB_DATA->unkBFA8[weapon].unk14);
            if (type == 0) {
                man->unk91++;
                man->unk92 |= 1 << m->no;
                for (j = 0; c->unk1[j] != 0xFF; j++) {
                    if (c->unk1[j] - 6 >= 0 && !((man->unk9C >> func_005289B8(c->unk1[j])) & 1)) {
                        man->unk9B++;
                        man->unk9C |= 1 << func_005289B8(c->unk1[j]);
                    }
                }
            } else if (type == 1) {
                man->unk93++;
                man->unk94 |= 1 << m->no;
                for (j = 0; c->unk1[j] != 0xFF; j++) {
                    if (c->unk1[j] - 6 >= 0 && !((man->unk9E >> func_005289B8(c->unk1[j])) & 1)) {
                        man->unk9D++;
                        man->unk9E |= 1 << func_005289B8(c->unk1[j]);
                    }
                }
            }
        }
    }

    tekiCmd = cmd + 6;
    e = BLGV_man->unk158;
    for (i = 0; i < man->unk3; i++, e++) {
        c = &tekiCmd[e->id];
        if (c->unkD == 1) {
            weapon = GLB_DATA->unk22FC[c->unkE & 0x7FFF].unk20;
        } else if (c->unkD == 3 && c->unk10 != 0xFFFF && func_00527E60(c->unkE) != 2) {
            weapon = GLB_DATA->unk22FC[c->unk10 & 0x7FFF].unk20;
        } else {
            continue;
        }
        if (BLGF_QueryWeapon(GLB_DATA->unkBFA8[weapon].unkF) == 0) {
            man->unk95++;
            man->unk96 |= 1 << e->no;
        }
    }

    d = BLGV_man->unk8650;
    e = BLGV_man->unk158;
    for (i = 0; i < man->unk3; i++, e++, d++) {
        c = &tekiCmd[e->id];
        mikata = 0;
        teki = 0;
        d->kind = c->unkD;
        for (j = 0; c->unk1[j] != 0xFF; j++) {
            if (c->unk1[j] < 6) {
                mikata++;
            } else {
                teki++;
            }
        }
        if (mikata != 0 && teki != 0) {
            d->target = 0xD;
        } else if (mikata >= 2 && teki == 0) {
            d->target = 0xB;
        } else if (mikata == 0 && teki >= 2) {
            d->target = 0xC;
        } else if (mikata != 0) {
            d->target = func_005289B8(c->unk1[0]);
        } else if (teki != 0) {
            d->target = func_005289B8(c->unk1[0]) + 6;
        } else {
            d->target = 0xE;
        }
        d->waza = c->unkE;
        d->unk4 = c->unk10;
    }
}
