#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059B5F4;
/* code */
s32 ShopMenu_Bright(s32 brightness)
{
    if (D_0059B5F4 != NULL) {
        ((u8 *)D_0059B5F4->state)[1] = brightness;
        return 0;
    }
    return -1;
}
