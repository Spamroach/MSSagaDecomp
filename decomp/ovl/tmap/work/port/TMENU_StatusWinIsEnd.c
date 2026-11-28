#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_0064FABC;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 TMENU_StatusWinIsEnd(void)
{
    return D_0064FABC == 0;
}
