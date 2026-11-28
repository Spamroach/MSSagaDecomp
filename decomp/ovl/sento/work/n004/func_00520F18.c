#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 0 for the special items 0x3B..0x3E, 1 for every other item. */
s32 func_00520F18(u16 itemNo)
{
    if (itemNo - 0x3B < 2U || itemNo == 0x3E || itemNo == 0x3D) {
        return 0;
    }
    return 1;
}
