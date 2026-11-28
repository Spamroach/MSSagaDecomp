#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632444;
/* code */
s32 SL_GetSaveKakuninStat(void)
{
    return *(s32 *)((u8 *)D_00632444->state + 0x4);
}
