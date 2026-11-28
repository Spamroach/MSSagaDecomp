#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the part number of equipment slot `slot` of party unit `unitNo`, or 0xFFFF for a negative unit number. */
u16 func_0056D930(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return 0xFFFF;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].part;
}
