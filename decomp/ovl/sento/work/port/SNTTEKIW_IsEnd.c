#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_00602870;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTTEKIW_IsEnd(void)
{
    return D_00602870 == 0;
}
