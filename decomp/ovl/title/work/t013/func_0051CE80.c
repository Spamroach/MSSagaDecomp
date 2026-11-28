#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 func_0051CEF8(u16 *list, s32 lo, s32 hi);
/* code */
/* Quicksorts list[lo..hi] in ascending order. */
void func_0051CE80(u16 *list, s32 lo, s32 hi)
{
    s32 mid;

    if (lo < hi) {
        mid = func_0051CEF8(list, lo, hi);
        func_0051CE80(list, lo, mid - 1);
        func_0051CE80(list, mid + 1, hi);
    }
}
