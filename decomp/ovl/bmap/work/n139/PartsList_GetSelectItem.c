#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059AD70;
extern s32 D_0059AD84;
extern s32 D_006589F0;
extern u16 D_00657E60[];
/* code */
/* Returns the item under the parts list cursor (-1: list not open, -2: disabled entry). */
s32 PartsList_GetSelectItem(void)
{
    if (D_0059AD70 != NULL) {
        if (D_00657E60[D_0059AD84 + D_006589F0] == 0xFFFE) {
            return -2;
        }
        return D_00657E60[D_0059AD84 + D_006589F0];
    }
    return -1;
}
