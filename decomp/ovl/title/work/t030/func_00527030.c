#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
#define CHARA_SORT_KEY(no) (((u8 *)0x1FEF03C)[(no) * 0x23])
/* code */
/* Quicksort partition step by character sort key: pivot is list[hi], returns its final index. */
s32 func_00527030(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        do {
            i++;
        } while (CHARA_SORT_KEY(list[i]) < CHARA_SORT_KEY(list[hi]));
        j--;
        if (i < j) {
            while (CHARA_SORT_KEY(list[hi]) < CHARA_SORT_KEY(list[j])) {
                j--;
                if (i >= j) {
                    break;
                }
            }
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
