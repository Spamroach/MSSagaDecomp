#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the type of equipment slot `slot` of party unit `unitNo`, or -1 for a negative unit number. */
s32 func_0056D8F8(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return -1;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].type;
}
