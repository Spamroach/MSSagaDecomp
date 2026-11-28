#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns a pointer into a packed data block from the offset table stored at +0xC. */
u8 *func_00129C00(u8 *block, s32 index)
{
    return block + ((s32 *)(block + 0xC))[index];
}
