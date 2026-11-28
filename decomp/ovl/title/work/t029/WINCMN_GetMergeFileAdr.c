#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 func_005269E8(void *file, s32 index);
/* code */
/* Returns the address of entry `index` inside a merged file. */
void *WINCMN_GetMergeFileAdr(void *file, s32 index)
{
    return (u8 *)file + func_005269E8(file, index);
}
