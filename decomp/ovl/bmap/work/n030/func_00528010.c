#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern f32 func_00527F10(f32 from, f32 to);
/* code */
/* Turns angle cur toward target by at most step, result wrapped into [-pi, pi). */
f32 func_00528010(f32 cur, f32 target, f32 step)
{
    f32 diff;

    diff = func_00527F10(cur, target);
    if (-step < diff && diff < step) {
        cur = target;
    } else if (diff > 0.0) {
        cur -= step;
    } else {
        cur += step;
    }
    if (cur >= 3.141592653589793) {
        cur = cur - 3.141592653589793 + -3.141592653589793;
    } else if (cur <= -3.141592653589793) {
        cur = cur + 3.141592653589793 + 3.141592653589793;
    }
    return cur;
}
