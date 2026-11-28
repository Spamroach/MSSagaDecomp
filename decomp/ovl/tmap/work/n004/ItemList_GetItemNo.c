#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_00591C30;
extern u16 D_0064FB00[];
extern s32 D_00651B30;
extern s32 D_00651B38;
/* code */
/* Returns the item number under the item list's cursor (-1 when the list is not open). */
s32 ItemList_GetItemNo(void)
{
    if (D_00591C30 == NULL) {
        return -1;
    }
    return D_0064FB00[D_00651B30 + D_00651B38];
}
