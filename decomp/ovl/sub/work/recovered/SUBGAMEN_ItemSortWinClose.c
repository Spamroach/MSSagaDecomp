#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_ItemSortWinClose(void)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_006C3F78->state;

    work->state = 4;
}
