#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Difference of two angles wrapped into [-pi, pi]. */
f32 func_00527F10(f32 from, f32 to)
{
    f32 diff;

    diff = from - to;
    if (diff > 3.141592653589793) {
        diff = diff - 3.141592653589793 + -3.141592653589793;
    } else if (diff <= -3.141592653589793) {
        diff = diff + 3.141592653589793 + 3.141592653589793;
    }
    return diff;
}
