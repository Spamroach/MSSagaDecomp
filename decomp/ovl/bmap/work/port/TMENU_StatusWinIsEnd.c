#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00633230;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 TMENU_StatusWinIsEnd(void)
{
    return D_00633230 == 0;
}
