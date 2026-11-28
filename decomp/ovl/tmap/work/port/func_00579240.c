#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Element count of a packed field descriptor (10-bit count, or 15-bit when wide is set). */
s32 func_00579240(u32 desc, u8 wide)
{
    s32 count;

    if (wide == 0) {
        count = (desc >> 16) & 0x3FF;
    } else {
        count = (desc >> 16) & 0x7FFF;
    }
    return count + 1;
}
