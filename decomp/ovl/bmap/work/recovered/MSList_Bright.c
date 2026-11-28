#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059ACFC;
/* code */
s32 MSList_Bright(s32 brightness)
{
    if (D_0059ACFC != NULL) {
        ((u8 *)D_0059ACFC->state)[1] = brightness;
        return 0;
    }
    return -1;
}
