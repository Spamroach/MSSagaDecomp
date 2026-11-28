#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectItemWinSuspendON(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->closing = 1;
}
