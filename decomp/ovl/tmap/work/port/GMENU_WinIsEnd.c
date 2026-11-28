#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_0064F8A8;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 GMENU_WinIsEnd(void)
{
    return D_0064F8A8 == 0;
}
