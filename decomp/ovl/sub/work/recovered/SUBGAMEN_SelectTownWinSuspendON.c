#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectTownWinSuspendON(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    work->closing = 1;
}
