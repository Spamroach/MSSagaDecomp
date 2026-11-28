#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00594DB4;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 func_005556D0(void)
{
    return D_00594DB4 != NULL;
}
