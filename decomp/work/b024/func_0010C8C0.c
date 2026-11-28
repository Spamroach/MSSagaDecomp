#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Distance between two volume levels on a piecewise scale: x1 in [-30,0], x4/3 in [-60,-31], x1/5 below. */
s32 func_0010C8C0(s32 volA, s32 volB)
{
    s32 hi;
    s32 lo;
    s32 dist;
    s32 result;

    if (volA >= volB) {
        hi = volA;
        lo = volB;
    } else {
        hi = volB;
        lo = volA;
    }
    if (hi >= -30 && hi <= 0) {
        if (lo >= -30 && lo <= 0) {
            return abs(hi - lo);
        }
        if (lo >= -60 && lo < -30) {
            result = abs(hi + 30) + abs(-31 - lo) * 1.3333333333333333;
        } else {
            dist = abs(hi + 30) + 40.0;
            result = dist + abs(-60 - lo) * 0.2;
        }
    } else if (hi >= -60 && hi < -30) {
        if (lo >= -60 && lo < -30) {
            result = abs(hi - lo) * 1.3333333333333333;
        } else {
            dist = abs(hi + 60) * 1.3333333333333333;
            result = dist + abs(-60 - lo) * 0.2;
        }
    } else {
        return abs(hi - lo) * 0.2;
    }
    return result;
}
