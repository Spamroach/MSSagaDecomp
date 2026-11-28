#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059ACF8;
extern s32 D_0059AD0C;
extern s32 D_00657E28;
/* code */
u8 MSList_IsSelect(void)
{
    return ((u8 *)D_0059ACF8->state + (D_0059AD0C + D_00657E28))[0x410];
}
