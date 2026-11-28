#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_0058BFAC;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 func_00541240(void)
{
    return D_0058BFAC != NULL;
}
