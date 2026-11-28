#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00630F50;
/* code */
s32 GM_GetJotaiBigFGMap(void)
{
    return ((s8 *)D_00630F50->state)[2];
}
