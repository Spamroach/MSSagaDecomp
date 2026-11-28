#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 BLGF_Rand(s32 min, s32 max);
/* code */
/* Chance test: true when a random roll in [0, range) falls in a random window of width percent (wrapping). */
s32 BLGF_PercentTest(s32 range, s32 percent)
{
    s32 start;
    s32 end;
    s32 wrap;
    s32 roll;

    wrap = -1;
    if (percent == 0) {
        return 0;
    }
    if (range < 2) {
        return 1;
    }
    start = BLGF_Rand(0, range - 1);
    end = start + (percent - 1);
    if (end >= range) {
        wrap = end - range;
        end = range - 1;
    }
    roll = BLGF_Rand(0, range - 1);
    if (wrap < 0) {
        if (roll >= start && roll <= end) {
            return 1;
        }
        return 0;
    }
    if (roll <= wrap || roll >= start) {
        return 1;
    }
    return 0;
}
