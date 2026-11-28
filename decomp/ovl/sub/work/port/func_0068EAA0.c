#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern s32 func_0068EB18(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0068EAA0(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0068EB18(list, left, right);
        func_0068EAA0(list, left, mid - 1);
        func_0068EAA0(list, mid + 1, right);
    }
}
