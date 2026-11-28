#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Returns how much a parameter with the given base value grows at tuning step level+1 (kind 0: 10% of base + 10 per level, 1: 5% + 3, 2: 8% + 2), at least 1. */
s32 ComonNaibu_CulcKaizoParam(s32 base, s32 level, s32 kind)
{
    f32 rate;
    s32 add;
    f32 unit;
    f32 diff;
    s32 prev;

    if (kind == 0) {
        rate = 10.0f;
        add = 10;
    } else if (kind == 1) {
        rate = 5.0f;
        add = 3;
    } else if (kind == 2) {
        rate = 8.0f;
        add = 2;
    }
    unit = base * rate / 100.0f;
    prev = unit * level + add * level;
    level++;
    diff = (unit * level + add * level) - prev;
    if (diff >= 1.0) {
        return diff;
    }
    return 1;
}
