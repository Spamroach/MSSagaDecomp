#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
extern Task *D_00519D88;
/* code */
/* Returns 1 once the fading-picture loader task has finished. */
s32 func_00517E10(void)
{
    return D_00519D88 == NULL;
}
