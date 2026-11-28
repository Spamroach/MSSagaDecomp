#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectItemWinRefreshForUse(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->flags |= 2;
}
