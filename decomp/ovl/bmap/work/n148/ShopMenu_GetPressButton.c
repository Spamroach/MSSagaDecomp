#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct ShopMenuWork { u8 state; u8 kind; u8 camera; s8 cursor; u8 count; u8 item[6]; u8 enable[6]; u8 pressButton; u8 pad12[2]; s32 shopNo; } ShopMenuWork;
extern Task *D_0059B5F8;
/* code */
/* Returns the button that closed the shop menu (-1 when it is not open). */
s32 ShopMenu_GetPressButton(void)
{
    if (D_0059B5F8 != NULL) {
        return ((ShopMenuWork *)D_0059B5F8->state)->pressButton;
    }
    return -1;
}
