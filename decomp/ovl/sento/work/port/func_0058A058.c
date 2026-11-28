#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0058A0D0(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0058A058(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0058A0D0(list, left, right);
        func_0058A058(list, left, mid - 1);
        func_0058A058(list, mid + 1, right);
    }
}
