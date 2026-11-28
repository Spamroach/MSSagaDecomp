#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
#define GLB_EQUIP ((GlbRecBFA8 *)0x01FE8FA8)
extern s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind);
extern s32 SentoNaibu_GetKakutoKogeki(u8 id, u16 bukiNo);
extern s32 SentoNaibu_GetShagekiKogeki(u8 id, u16 bukiNo);
extern s32 SentoNaibu_GetKakutoCritical(u8 id);
extern s32 SentoNaibu_GetShagekiCritical(u8 id);
extern s32 func_00562130(u16 waza);
/* code */
/* Rolls one attack of attacker on target with weapon waza: critical / resisted result (returned) and
 * the damage, written as a negative value into damage[0] (damage[1..2] are cleared). */
u8 func_005621A0(u8 attacker, u8 target, u16 waza, s32 *damage, u8 flags)
{
    GlbRecBFA8 *equip;
    u8 sure;
    s32 i;
    s32 power;
    s32 soko;
    s32 jitter;
    s32 rate;
    s32 resist;
    s32 result;

    result = 0;
    if (flags & 2) {
        rate = 20;
    } else if (flags & 4) {
        rate = 40;
    } else if (flags & 8) {
        rate = 60;
    } else {
        rate = 0;
    }
    sure = (((RND_Godo0() >> 8) * 100) >> 24) < rate;
    for (i = 2; i >= 0; i--) {
        damage[i] = 0;
    }
    if (waza == 0x7FFF) {
        power = SentoNaibu_GetKakutoKogeki(attacker, 0x7FFF);
        rate = SentoNaibu_GetKakutoCritical(attacker) / 50;
    } else {
        equip = &GLB_EQUIP[GLB_DATA->unk22FC[waza].unk20];
        if (func_00562130(waza) == 0) {
            power = SentoNaibu_GetKakutoKogeki(attacker, waza);
            rate = SentoNaibu_GetKakutoCritical(attacker) / 50 + equip->unk5;
        } else {
            power = SentoNaibu_GetShagekiKogeki(attacker, waza);
            rate = SentoNaibu_GetShagekiCritical(attacker) / 50 + equip->unk5;
        }
    }
    if (sure == 1 || (((RND_Godo0() >> 8) * 100) >> 24) < rate) {
        result = 1;
        soko = 0;
        if ((((RND_Godo0() >> 8) * 100) >> 24) < 50 && SentoNaibu_SentoTokushuChk(target, 0xE) == 0) {
            if (target < 6) {
                resist = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[target]].unk0].unk74;
                if (resist & 0x100) {
                    if ((((RND_Godo0() >> 8) * 100) >> 24) < 50) {
                        result = 3;
                    }
                } else if (!(resist & 0x200)) {
                    result = 3;
                }
            } else {
                resist = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[target - 6].unk0].unk2].unk5C;
                if (resist & 0x100) {
                    if ((((RND_Godo0() >> 8) * 100) >> 24) < 50) {
                        result = 3;
                    }
                } else if (!(resist & 0x200)) {
                    result = 3;
                }
            }
        }
    } else {
        soko = 0;
        if (!(flags & 1)) {
            soko = Naibu_GetMsSoko(target);
        }
    }
    if (result & 1) {
        rate = (((RND_Godo0() >> 8) * 11) >> 24) + 115;
    } else {
        rate = (((RND_Godo0() >> 8) * 11) >> 24) + 95;
    }
    jitter = (((RND_Godo0() >> 8) * 3) >> 24) - 1;
    *damage -= power * rate / 100 - soko + jitter;

    if (*damage > 0) {
        *damage = 0;
    }
    return result;
}
