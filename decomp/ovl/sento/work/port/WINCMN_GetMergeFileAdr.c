#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00589BB8(void *file, s32 index);
/* code */
/* Returns the address of entry `index` inside a merged file. */
void *WINCMN_GetMergeFileAdr(void *file, s32 index)
{
    return (u8 *)file + func_00589BB8(file, index);
}
