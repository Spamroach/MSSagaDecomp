#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct ItemSortItemRec { char name[0x1F]; u8 kind; u16 no; u8 pad22[2]; s32 unk24; } ItemSortItemRec;
#define ITEMSORT_ITEM ((ItemSortItemRec *)0x01FDF2FC)
/* code */
/* Quicksort partition by item name (pivot = list[right]); returns the final index of the pivot. */
s32 func_0068E930(u16 *list, s32 left, s32 right)
{
    s32 i;
    s32 j;
    u16 tmp;

    i = left - 1;
    j = right;
    for (;;) {
        while (strcmp(ITEMSORT_ITEM[list[++i]].name, ITEMSORT_ITEM[list[right]].name) < 0) {
        }
        while (--j > i && strcmp(ITEMSORT_ITEM[list[j]].name, ITEMSORT_ITEM[list[right]].name) > 0) {
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[right];
    list[right] = tmp;
    return i;
}
