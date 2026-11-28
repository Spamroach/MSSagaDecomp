#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00630F50;
/* code */
void GM_SetPadBigFGMap(void)
{
    ((s8 *)D_00630F50->state)[2] = 2;
}
