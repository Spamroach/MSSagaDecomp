#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the message number of the name of item `itemNo` (by item kind), or -1 for no item. */
s32 func_0056C968(s32 itemNo)
{
    GlbItemRow *row;
    u8 kind;
    u16 infoNo;

    if (itemNo < 0 || itemNo == 0xFFFF) {
        return -1;
    }
    row = GLB_ITEM_ROW(itemNo);
    kind = GLB_ITEM_KIND(row);
    if (kind == 0) {
        return GLB_ITEM_INFONO(row) + 0x71;
    }
    if (kind == 1) {
        return GLB_ITEM_INFONO(row) + 0xCD;
    }
    infoNo = GLB_ITEM_INFONO(row);
    if (GLB_DATA->unkF6A8[infoNo].unk0 < 6) {
        return infoNo + 0x19C;
    }
    return infoNo + 0x149;
}
