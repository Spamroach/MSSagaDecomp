#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_00591C30;
extern s8 D_00651720[0x404];
extern s32 D_00651B30;
extern s32 D_00651B38;
/* code */
/* Returns the stock unit index of the entry under the item list's cursor (-1: not a unit / list not open). */
s32 ItemList_GetStockUnitIdx(void)
{
    if (D_00591C30 == NULL) {
        return -1;
    }
    return D_00651720[D_00651B30 + D_00651B38];
}
