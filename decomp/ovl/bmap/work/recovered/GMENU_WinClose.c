#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00630EA8;
/* code */
void GMENU_WinClose(void)
{
    ((s8 *)D_00630EA8->state)[0] = 4;
}
