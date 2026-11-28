#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* code */
/* Returns the offset of entry `index` from a merged file's header table. */
s32 func_005269E8(void *file, s32 index)
{
    return ((s32 *)file)[index + 3];
}
