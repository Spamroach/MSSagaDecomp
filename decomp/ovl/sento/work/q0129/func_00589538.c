#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Number of steps a rolling gauge counter takes to cover a difference (more steps per decimal digit). */
s32 func_00589538(s32 diff)
{
    s32 dist = diff;

    if (dist >= 0) {
        dist = diff;
    } else {
        dist = -dist;
    }

    if (dist >= 0 && dist < 10) {
        return dist;
    }
    if (dist >= 10 && dist < 100) {
        return dist / 10 + 9;
    }
    if (dist >= 100 && dist < 1000) {
        return dist / 100 + 18;
    }
    if (dist >= 1000 && dist < 10000) {
        return dist / 1000 + 27;
    }
    if (dist >= 10000 && dist < 100000) {
        return dist / 10000 + 36;
    }
    return 0;
}
