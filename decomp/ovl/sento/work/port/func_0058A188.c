#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0058A200(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0058A188(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0058A200(list, left, right);
        func_0058A188(list, left, mid - 1);
        func_0058A188(list, mid + 1, right);
    }
}
