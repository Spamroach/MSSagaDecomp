#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the address of chunk `index` of a packed file, with the header offset rounded down to 4 bytes. */
void *func_0012E6E8(void *data, u8 index)
{
    return (u8 *)data + ((((u32 *)data)[index + 3] >> 2) << 2);
}
