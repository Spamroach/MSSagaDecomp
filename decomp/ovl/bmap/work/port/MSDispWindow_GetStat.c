#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_006573BC;
/* code */
/* Returns nonzero while the config window is open. */
s32 MSDispWindow_GetStat(void)
{
    return D_006573BC;
}
