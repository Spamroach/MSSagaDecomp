#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectBusoWinSuspendON(void)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_006C50D0->state;

    work->closing = 1;
}
