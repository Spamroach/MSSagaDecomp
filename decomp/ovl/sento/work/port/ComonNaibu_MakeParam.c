#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Clamps a parameter value to 0..999 (or 0..9999 when big is set) for display. */
s32 ComonNaibu_MakeParam(s16 value, s8 big)
{
    s32 max = 999;

    if (big) {
        max = 9999;
    }
    if (value < 0) {
        return 0;
    }
    if (value > max) {
        return max;
    }
    return value;
}
