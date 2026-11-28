#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
extern Task *D_00519D84;
/* code */
/* Returns 1 once the scrolling-picture loader task has finished. */
s32 func_00517CF0(void)
{
    return D_00519D84 == NULL;
}
