#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_0058A058(u16 *list, s32 lo, s32 hi);
/* code */
/* Sorts a list of technique numbers into ascending order. */
void WINCMN_GetTechnicSortList(u16 *list, s32 num)
{
    if (num >= 2) {
        func_0058A058(list, 0, num - 1);
    }
}
