#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_005A62B8;
/* code */
void ECAPW_WinSuspendOFF(void)
{
    ((s8 *)D_005A62B8->state)[2] = 0;
}
