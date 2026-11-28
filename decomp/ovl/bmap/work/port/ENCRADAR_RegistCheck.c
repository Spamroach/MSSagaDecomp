#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00596C7C;
/* code */
/* Returns nonzero while the config window is open. */
s32 ENCRADAR_RegistCheck(void)
{
    return D_00596C7C;
}
