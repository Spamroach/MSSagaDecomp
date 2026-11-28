#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SobiInfoWinClose(void)
{
    SobiInfoWinWork *work = (SobiInfoWinWork *)D_006C5330->state;

    work->state = 4;
}
