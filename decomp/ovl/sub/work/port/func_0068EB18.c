#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct GlbItemBox { s32 unk0; u16 id[983]; s8 count[983]; } GlbItemBox;
#define GLB_ITEM_BOX ((GlbItemBox *)0x01FDD000)
/* code */
/* Quicksort partition of an item id list, descending by each item's count in the item box; returns the pivot's final index. */
s32 func_0068EB18(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        while (GLB_ITEM_BOX->count[list[hi]] < GLB_ITEM_BOX->count[list[++i]]) {
        }
        while (i < --j && GLB_ITEM_BOX->count[list[j]] < GLB_ITEM_BOX->count[list[hi]]) {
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
