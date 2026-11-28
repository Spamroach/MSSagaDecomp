#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct ShopMenuWork { u8 state; u8 kind; u8 camera; s8 cursor; u8 count; u8 item[6]; u8 enable[6]; u8 pressButton; u8 pad12[2]; s32 shopNo; } ShopMenuWork;
extern Task *D_0059B5F8;
extern s8 D_005A6148[][6];
/* code */
/* Puts the cursor on the menu entry with the given id; returns -1 when the menu is not open or has no such entry. */
s32 ShopMenu_SetCursorPos(s32 pos)
{
    ShopMenuWork *work;
    s32 i;
    s32 j;

    if (D_0059B5F8 != NULL) {
        work = (ShopMenuWork *)D_0059B5F8->state;
        for (i = 0; i < 6; i++) {
            if (D_005A6148[work->kind][i] == pos) {
                break;
            }
        }
        for (j = 0; j < 6; j++) {
            if (work->item[j] == i) {
                work->cursor = j;
                return 0;
            }
        }
    }
    return -1;
}
