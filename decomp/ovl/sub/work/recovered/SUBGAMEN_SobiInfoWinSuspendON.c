#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SobiInfoWinSuspendON(void)
{
    SobiInfoWinWork *work = (SobiInfoWinWork *)D_006C5330->state;

    work->closing = 1;
}
