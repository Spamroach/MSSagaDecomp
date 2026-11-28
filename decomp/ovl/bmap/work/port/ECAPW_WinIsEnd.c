#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_005A62B8;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 ECAPW_WinIsEnd(void)
{
    return D_005A62B8 == 0;
}
