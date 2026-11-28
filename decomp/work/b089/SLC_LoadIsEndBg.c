#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_004EFB14;
/* code */
/* Returns nonzero once the background load has finished. */
s32 SLC_LoadIsEndBg(void)
{
    return D_004EFB14;
}
