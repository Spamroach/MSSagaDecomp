#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the address of chunk `index` of a packed file: data plus the offset stored in its header table at +0xC. */
void *func_0012E288(void *data, s32 index)
{
    return (u8 *)data + ((s32 *)data)[index + 3];
}
