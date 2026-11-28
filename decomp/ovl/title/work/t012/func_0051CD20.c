#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 func_0051CD98(u16 *list, s32 left, s32 right);
/* code */
/* Quicksorts list[left..right] (item numbers) with the second ordering (partition: func_0051CD98). */
void func_0051CD20(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0051CD98(list, left, right);
        func_0051CD20(list, left, mid - 1);
        func_0051CD20(list, mid + 1, right);
    }
}
