#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00657E24;
/* code */
/* Returns nonzero while the config window is open. */
s32 MSList_GetPressButton(void)
{
    return D_00657E24;
}
