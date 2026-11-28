#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_006573B0;
/* code */
s32 MSDispWindow_Rotation(s32 mode)
{
    D_006573B0 = mode;
    return 0;
}
