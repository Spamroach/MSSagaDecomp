#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[8]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; u8 pad80[0x1A14]; s8 bestList; u8 pad1A95[2]; s8 maxWeaponCharge; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 pad7; } BlgDecision;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 pad8D[0x17]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
extern BlgManager *BLGV_man;
extern u16 D_0060A380[5][14];
extern s32 func_00527E60(s32 partNo);
/* code */
/* Looks up a charge part in the enemy's charge history: mode 1 marks it used (clearing all marks once enough were used), -1 unmarks it, otherwise returns whether it is marked. */
s32 BLGF_QueryHistoryCharge(BlgEnemy *e, s32 partNo, s32 mode)
{
    u16 *history;
    s32 i;
    s32 j;
    s32 usable;
    s32 used;

    history = D_0060A380[e->id];
    if (BLGV_man->unk8C == 0 || mode == -1) {
        for (i = 0; i < 14; i++) {
            if ((history[i] >> 1) == partNo) {
                if (mode == 1) {
                    history[i] |= 1;
                    usable = 0;
                    used = 0;
                    for (j = 0; j < 14; j++) {
                        used += history[j] & 1;
                        if ((history[j] & 0xFFFE) != 0xFFFE && func_00527E60(history[j] >> 1) != 2) {
                            usable++;
                        }
                    }
                    if (used >= usable || used >= 5) {
                        for (j = 0; j < 14; j++) {
                            history[j] &= 0xFFFE;
                        }
                    }
                    return 0;
                } else if (mode == -1) {
                    history[i] &= 0xFFFE;
                } else if (history[i] & 1) {
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}
