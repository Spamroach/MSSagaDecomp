#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00633180;
/* code */
s32 MCW_GetMcWindowKey(void)
{
    return *(s32 *)((u8 *)D_00633180->state + 0x8);
}
