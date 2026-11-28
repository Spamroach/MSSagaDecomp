#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00658A08;
/* code */
/* Returns nonzero while the config window is open. */
s32 PilotList_GetPressButton(void)
{
    return D_00658A08;
}
