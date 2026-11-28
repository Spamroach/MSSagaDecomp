#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 func_00527030(u16 *list, s32 lo, s32 hi);
extern void func_00526FB8(u16 *list, s32 lo, s32 hi);
/* code */
/* Quicksort of list[lo..hi] by the sort key of each character. */
void func_00526FB8(u16 *list, s32 lo, s32 hi)
{
    s32 mid;

    if (lo < hi) {
        mid = func_00527030(list, lo, hi);
        func_00526FB8(list, lo, mid - 1);
        func_00526FB8(list, mid + 1, hi);
    }
}
