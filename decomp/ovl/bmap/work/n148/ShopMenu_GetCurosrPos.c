#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct ShopMenuWork { u8 state; u8 kind; u8 camera; s8 cursor; u8 count; u8 item[6]; u8 enable[6]; u8 pressButton; u8 pad12[2]; s32 shopNo; } ShopMenuWork;
extern Task *D_0059B5F8;
extern s8 D_005A6148[][6];
/* code */
/* Returns the menu entry id under the cursor (-1 when the menu is not open). */
s32 ShopMenu_GetCurosrPos(void)
{
    ShopMenuWork *work;

    if (D_0059B5F8 != NULL) {
        work = (ShopMenuWork *)D_0059B5F8->state;
        return D_005A6148[work->kind][work->item[work->cursor]];
    }
    return -1;
}
