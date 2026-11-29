#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgChargeRule { s8 base; s8 step; s8 low; s8 high; } BlgChargeRule;
typedef struct BlgSaveLayout { u8 pad0[0xB8]; s8 chargeBonus[8]; } BlgSaveLayout;
extern BlgChargeRule D_0058FD08[];
/* code */
/* Picks how much charge an enemy will use this turn from its charge rule; -1 means it skips charging. */
s32 BLGF_LogicGetUsableCharge(BlgEnemy *e)
{
    BlgChargeRule *rule;
    s32 kind;
    s32 percent;
    s32 high;
    s32 low;
    s32 charge;

    kind = e->unk44;
    if (e->unk45 == 0) {
        return 0;
    }
    if (BLGV_man->turn >= 2) {
        if (kind == 6) {
            kind = 0;
        } else if (kind == 7) {
            kind = 1;
        }
    }
    if (kind == 8 && e->nowCharge >= e->maxWeaponCharge) {
        kind = 0;
    }
    rule = &D_0058FD08[kind];
    e->chargeKind = kind;
    if (e->nowCharge < e->maxCharge) {
        percent = rule->base - e->nowCharge * rule->step;
        percent += ((BlgSaveLayout *)BLGV_save)->chargeBonus[e->id];
        if (percent >= 100) {
            percent = 100;
        }
        if (BLGF_PercentTest(100, percent) == 1) {
            ((BlgSaveLayout *)BLGV_save)->chargeBonus[e->id] = 0;
            return -1;
        }
        ((BlgSaveLayout *)BLGV_save)->chargeBonus[e->id] = percent;
    }
    low = rule->low;
    if (low == 0) {
        return e->nowCharge;
    }
    high = rule->high;
    if (high == 0) {
        high = e->nowCharge;
    } else if (high < 0) {
        high = e->nowCharge - high;
    }
    charge = BLGF_Rand((high - low < 4) ? low : high - 3, high);
    if (e->nowCharge < e->maxCharge) {
        return charge;
    }
    return e->nowCharge;
}
