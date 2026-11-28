#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns byte `slot` (unk12..unk15) of a unit record: negative numbers are stock units (~no), others party units. */
u8 func_0056D8B0(s32 unitNo, s32 slot)
{
    s32 index = unitNo;
    if (unitNo < 0) index = -1 - unitNo;
    if (unitNo < 0) {
        return (&GLB_DATA->unkBD8[index].unk12)[slot];
    }
    return (&GLB_DATA->unk1DA8[index].unk12)[slot];
}
