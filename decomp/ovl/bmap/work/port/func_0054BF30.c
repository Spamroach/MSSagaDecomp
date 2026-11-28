#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0054BF30(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}
