#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern s32 func_00683770(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_006836F8(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_00683770(list, left, right);
        func_006836F8(list, left, mid - 1);
        func_006836F8(list, mid + 1, right);
    }
}
