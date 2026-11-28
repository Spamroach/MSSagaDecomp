#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SobiSetUpWinSuspendON(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->unk1C = 1;
}
