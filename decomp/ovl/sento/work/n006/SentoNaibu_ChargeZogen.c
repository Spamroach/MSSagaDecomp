#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetMaxCharge(u8 id);
/* code */
/* Adds delta to a unit's charge gauge, clamped to 0..max; returns the new charge (-1 for a bad id). */
s32 SentoNaibu_ChargeZogen(u8 id, s32 delta)
{
    s32 maxCharge = SentoNaibu_GetMaxCharge(id);
    s32 side = TekiMikataHantei(id);
    s8 *charge;
    s32 value;

    if (side == 1) {
        charge = (s8 *)&GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk1;
    } else if (side == 2) {
        charge = (s8 *)&GLB_DATA->unk12F60[id - 6].unk8;
    } else {
        return -1;
    }
    value = *charge;
    value += delta;
    if (maxCharge < value) {
        *charge = maxCharge;
    } else if (value < 0) {
        *charge = 0;
    } else {
        *charge = value;
    }
    return *charge;
}
