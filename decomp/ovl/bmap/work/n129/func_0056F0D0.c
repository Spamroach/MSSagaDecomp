#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0056D968(s32 unitNo, s32 *parts, u8 *counts);
/* code */
/* Checks whether the unit has a part of a kind that occupies weapon side 0 or 1. */
s32 func_0056F0D0(s32 unitNo, s32 side)
{
    s32 items[9];
    s8 kindCount[13];

    func_0056D968(unitNo, items, (u8 *)kindCount);
    if (side == 0) {
        if (kindCount[7] || kindCount[9] || kindCount[11] || kindCount[12]) {
            return 1;
        }
    } else if (side == 1) {
        if (kindCount[8] || kindCount[10]) {
            return 1;
        }
    }
    return 0;
}
