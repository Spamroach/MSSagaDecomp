#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_00585C74;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 func_0054FB20(void)
{
    return D_00585C74 != NULL;
}
