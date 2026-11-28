#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
u8 *func_00572B38(u8 *base, s32 index)
{
    return base + ((s32 *)base)[index + 3];
}
