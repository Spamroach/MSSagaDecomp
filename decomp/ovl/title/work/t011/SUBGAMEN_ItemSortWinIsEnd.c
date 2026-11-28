#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_005439D8;
/* code */
/* Returns 1 when the item sort window task no longer exists. */
s32 SUBGAMEN_ItemSortWinIsEnd(void)
{
    return D_005439D8 == NULL;
}
