#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind);
extern u8 D_005EC4C0[];
/* code */
/* Applies the attacker's and target's special abilities to the three damage values and clamps them to +-9999. */
void func_00562538(u8 attacker, u8 target, s32 *damage)
{
    if (SentoNaibu_SentoTokushuChk(attacker, 0xF) > 0) {
        damage[0] += Naibu_GetCharSeishin(attacker);
    }
    if (SentoNaibu_SentoTokushuChk(attacker, 0x10) > 0) {
        damage[0] += Naibu_GetCharSeishin(attacker) * 2;
    }
    if (SentoNaibu_SentoTokushuChk(target, 0xD) > 0) {
        damage[0] /= 5;
        damage[1] /= 5;
        damage[2] /= 5;
    }
    if (SentoNaibu_SentoTokushuChk(target, 0xE) > 0) {
        damage[0] = 0;
        damage[1] = 0;
        damage[2] = 0;
    }
    if (D_005EC4C0[target] == 1) {
        damage[0] /= 2;
        damage[1] /= 2;
        damage[2] /= 2;
    }
    if (damage[0] < -9999) {
        damage[0] = -9999;
    }
    if (damage[0] > 9999) {
        damage[0] = 9999;
    }
    if (damage[1] < -9999) {
        damage[1] = -9999;
    }
    if (damage[1] > 9999) {
        damage[1] = 9999;
    }
    if (damage[2] < -9999) {
        damage[2] = -9999;
    }
    if (damage[2] > 9999) {
        damage[2] = 9999;
    }
}
