#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
/* Returns the offset of entry `index` from a merged file's header table. */
s32 func_00683258(void *file, s32 index)
{
    return ((s32 *)file)[index + 3];
}
