#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Quicksort partition of a u16 list in ascending order; returns the pivot's final index. */
s32 func_0058A0D0(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        while (list[++i] < list[hi]) {
        }
        while (i < --j && list[j] > list[hi]) {
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[hi];
    list[hi] = tmp;
    return i;
}
