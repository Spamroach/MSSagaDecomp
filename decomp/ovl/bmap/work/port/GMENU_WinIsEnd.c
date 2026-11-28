#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00630EA8;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 GMENU_WinIsEnd(void)
{
    return D_00630EA8 == 0;
}
