#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern s32 func_0068E930(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) by item name. */
void sortItem_Aiueo(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0068E930(list, left, right);
        sortItem_Aiueo(list, left, mid - 1);
        sortItem_Aiueo(list, mid + 1, right);
    }
}
