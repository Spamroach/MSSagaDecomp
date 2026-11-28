#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern s32 func_006838A0(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_00683828(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_006838A0(list, left, right);
        func_00683828(list, left, mid - 1);
        func_00683828(list, mid + 1, right);
    }
}
