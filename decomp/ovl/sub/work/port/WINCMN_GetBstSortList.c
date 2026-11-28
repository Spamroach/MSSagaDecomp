#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void func_00683828(u16 *list, s32 lo, s32 hi);
#define CHARA_SORT_KEY(no) (((u8 *)0x1FEF03C)[(no) * 0x23])
/* code */
/* Sorts a list of character numbers by sort key, then by number among equal keys. */
void WINCMN_GetBstSortList(u16 *list, s32 num)
{
    s32 i;
    u16 a;
    u16 b;

    if (num >= 2) {
        func_00683828(list, 0, num - 1);
        for (i = 0; i <= num - 2; i++) {
            a = list[i];
            b = list[i + 1];
            if (CHARA_SORT_KEY(a) == CHARA_SORT_KEY(b) && b < a) {
                list[i] = b;
                list[i + 1] = a;
            }
        }
    }
}
