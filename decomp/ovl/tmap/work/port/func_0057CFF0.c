#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0057CFF0(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}
