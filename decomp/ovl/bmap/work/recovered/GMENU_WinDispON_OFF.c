#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00630EA8;
/* code */
void GMENU_WinDispON_OFF(s32 display)
{
    ((s8 *)D_00630EA8->state)[7] = display;
}
