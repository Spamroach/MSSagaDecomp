#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00651C14;
/* code */
/* Returns nonzero while the config window is open. */
s32 MSDispWindow_GetStat(void)
{
    return D_00651C14;
}
