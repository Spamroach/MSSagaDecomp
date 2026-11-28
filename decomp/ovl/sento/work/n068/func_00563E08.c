#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
extern u8 func_005621A0(u8 attacker, u8 target, u16 waza, s32 *damage, u8 flags);
extern u8 D_0059DE20[];
extern u16 D_0059DF88[];
extern u16 D_0059DFA0[][8];
/* code */
/* Rolls skill `skill` of attacker on target (choosing the weapon for skill kinds that need one), scales the
 * damage by the skill's rate and adds it to total[0..2]; returns the roll result of func_005621A0. */
u8 func_00563E08(u8 attacker, u8 target, u16 skill, u16 weapon, u8 level, s32 *total)
{
    GlbRec12024 *waza;
    s16 items[8];
    s16 kinds[8];
    s32 damage[3];
    u8 result;
    u8 flags;
    s32 count;
    s32 i;
    u8 j;
    u16 rate;

    waza = &GLB_DATA->unk12024[skill];
    damage[2] = 0;
    damage[1] = 0;
    damage[0] = 0;
    result = 0;
    flags = 0;
    if (waza->unk1A == 6) {
        if (skill >= 0x31) {
            skill = D_0059DE20[skill - 0x31];
        }
        result = func_005621A0(attacker, target, weapon, damage, 0);
        rate = D_0059DFA0[skill - 0x2B][level];
        damage[0] = damage[0] * rate / 100;
        damage[1] = damage[1] * rate / 100;
        damage[2] = damage[2] * rate / 100;
    } else {
        switch (waza->unk1A) {
        case 4:
            flags = 1;
            /* fallthrough */
        case 0:
        case 2:
        case 5:
        case 7:
            weapon = 0x7FFF;
            /* fallthrough */
        case 1:
        case 3:
        case 8:
            if (weapon == 0x7FFF) {
                count = SentoNaibu_GetSobiBuki(attacker, (u16 *)items, (u16 *)kinds);
                weapon = 0xFFFF;
                for (i = 0; i < count && items[i] != -1; i++) {
                    if (kinds[i] == 0) {
                        if (items[i] == 0x260) {
                            weapon = 0x261;
                        } else {
                            weapon = items[i];
                        }
                        break;
                    }
                }
                if (weapon == 0xFFFF) {
                    if (LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[GLB_DATA->unk12F60[attacker - 6].unk0].unk2) == 2) {
                        weapon = 0x7FFF;
                    } else {
                        weapon = 0x261;
                    }
                }
            }
            for (j = 0; j < 3 && waza->unk1C[j] != 0xFF; j++) {
                if (waza->unk1C[j] == 0x43) {
                    flags |= 2;
                    break;
                } else if (waza->unk1C[j] == 0x44) {
                    flags |= 4;
                    break;
                } else if (waza->unk1C[j] == 0x45) {
                    flags |= 8;
                    break;
                }
            }
            result = func_005621A0(attacker, target, weapon, damage, flags);
            if (waza->unk22 == 9) {
                rate = (((RND_Godo0() >> 8) * 6 >> 24) + 3) * 100;
            } else if (waza->unk22 == 10) {
                rate = ((RND_Godo0() >> 30) + 2) * 100;
            } else {
                rate = D_0059DF88[waza->unk22];
            }
            damage[0] = damage[0] * rate / 100;
            damage[1] = damage[1] * rate / 100;
            damage[2] = damage[2] * rate / 100;
            break;
        case 15: /* kinds 9-15 deal no damage */
            break;
        }
    }
    total[0] += damage[0];
    total[1] += damage[1];
    total[2] += damage[2];
    return result;
}
