#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern s32 func_00699648(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_006995D0(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_00699648(list, left, right);
        func_006995D0(list, left, mid - 1);
        func_006995D0(list, mid + 1, right);
    }
}
