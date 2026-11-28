#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_0064FAB0;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 TMENU_KaiLvWinIsEnd(void)
{
    return D_0064FAB0 == 0;
}
