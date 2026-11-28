#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; u8 pad80[0x1A14]; s8 bestList; u8 pad1A95[2]; s8 maxWeaponCharge; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 pad7; } BlgDecision;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 pad8D[0x17]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
/* code */
/* Writes each enemy's decided action into its battle command (kind, target list, technique) and its action code into tekiKodo. */
void func_00527EA8(SentoComd *cmd, s8 *tekiKodo)
{
    BlgManager *man;
    BlgEnemy *e;
    BlgDecision *d;
    SentoComd *c;
    s8 *kodo;
    s32 i;
    s32 n;
    s32 k;

    man = BLGV_man;
    e = man->unk158;
    d = man->unk8650;
    if (man->unk8C == 0) {
        memset(cmd, 0xFF, 0x5A);
        memset(tekiKodo, 0xFF, 5);
    }
    for (i = 0; i < man->unk3; i++, e++, d++) {
        c = &cmd[e->id];
        if (man->unk8C != 0) {
            if (e->unk45 == 0 || d->kind != 3) {
                continue;
            }
            memset(c, 0xFF, 0x12);
        }
        kodo = NULL;
        if (tekiKodo != NULL) {
            kodo = &tekiKodo[e->id];
        }
        c->unk0 = e->id + 6;
        c->unkD = d->kind;
        if (d->target < 11) {
            if (d->target < 6) {
                c->unk1[0] = BLGV_man->unkA4[d->target].id;
            } else if ((man->unk8B >> e->no) & 1) {
                c->unk1[0] = d->target;
            } else {
                c->unk1[0] = BLGV_man->unk158[d->target - 6].id + 6;
            }
            c->unk1[1] = 0xFF;
        } else if (d->target == 11) {
            for (n = 0; n < man->unk2; n++) {
                c->unk1[n] = BLGV_man->unkA4[n].id;
            }
            c->unk1[n] = 0xFF;
        } else if (d->target == 12) {
            if ((man->unk8B >> e->no) & 1) {
                for (k = 0, n = 0; k < 5; k++) {
                    if ((BLGV_man->unk8A >> k) & 1) {
                        c->unk1[n++] = k + 6;
                    }
                }
            } else {
                for (n = 0; n < man->unk3; n++) {
                    c->unk1[n] = BLGV_man->unk158[n].id + 6;
                }
            }
            c->unk1[n] = 0xFF;
        } else if (d->target == 13) {
            for (n = 0; n < man->unk2; n++) {
                c->unk1[n] = BLGV_man->unkA4[n].id;
            }
            for (; n < man->unk2 + man->unk3; n++) {
                c->unk1[n] = BLGV_man->unk158[n - man->unk2].id + 6;
            }
            c->unk1[n] = 0xFF;
        } else {
            c->unk1[0] = 0xFF;
        }
        c->unkE = d->waza;
        c->unk10 = d->unk4;
        if (d->kodo != 5 && kodo != NULL) {
            *kodo = d->kodo;
        }
    }
}
