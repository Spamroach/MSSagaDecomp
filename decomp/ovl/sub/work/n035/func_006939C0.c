#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Converts an item number to its index in the parts/weapon name table (two ranges with different offsets). */
s32 func_006939C0(u16 itemNo)
{
    if (itemNo < 0x15F) {
        return itemNo - 0x27;
    }
    return itemNo - 0x7A;
}
