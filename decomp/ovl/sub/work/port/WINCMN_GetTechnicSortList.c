#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void func_006836F8(u16 *list, s32 lo, s32 hi);
/* code */
/* Sorts a list of technique numbers into ascending order. */
void WINCMN_GetTechnicSortList(u16 *list, s32 num)
{
    if (num >= 2) {
        func_006836F8(list, 0, num - 1);
    }
}
