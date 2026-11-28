#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Returns 1 when the value is negative (sign bit set). */
s32 func_00579238(s32 value)
{
    if (value < 0) {
        return 1;
    }
    return 0;
}
