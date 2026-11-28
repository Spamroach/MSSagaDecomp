#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
#define CHARA_SORT_KEY(no) (((u8 *)0x1FEF03C)[(no) * 0x23])
extern void func_0058A188(u16 *list, s32 lo, s32 hi);
/* code */
/* Sorts a list of character numbers by sort key, then by number among equal keys. */
void WINCMN_GetBstSortList(u16 *list, s32 num)
{
    s32 i;
    u16 a;
    u16 b;

    if (num >= 2) {
        func_0058A188(list, 0, num - 1);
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
