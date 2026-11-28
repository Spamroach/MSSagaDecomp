#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_006573AC;
/* code */
/* Asks the viewer task to rebuild the MS model. */
s32 MSDispWindow_Refresh(void)
{
    D_006573AC = 1;
    return 0;
}
