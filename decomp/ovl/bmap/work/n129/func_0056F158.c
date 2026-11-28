#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0056D968(s32 unitNo, s32 *parts, u8 *counts);
/* code */
/* Returns -1 when the unit has parts of kinds 1, 2 and 3 equipped, otherwise 0. */
s32 func_0056F158(s32 unitNo)
{
    s32 items[9];
    s8 kindCount[13];
    s32 result;

    result = -1;
    func_0056D968(unitNo, items, (u8 *)kindCount);
    if (kindCount[1] == 0 || kindCount[2] == 0 || kindCount[3] == 0) {
        result = 0;
    }
    return result;
}
