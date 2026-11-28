#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void func_00526E88(u16 *list, s32 lo, s32 hi);
/* code */
/* Sorts a list of technique numbers into ascending order. */
void WINCMN_GetTechnicSortList(u16 *list, s32 num)
{
    if (num >= 2) {
        func_00526E88(list, 0, num - 1);
    }
}
