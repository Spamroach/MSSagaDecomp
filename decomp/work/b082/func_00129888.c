#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the address of entry index in a packed file (offset table at +0xC). */
void *func_00129888(u8 *pack, s32 index)
{
    return pack + ((s32 *)(pack + 0xC))[index];
}
