#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SobiSetUpWinSuspendOFF(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->state = 3;
    work->unk1C = 0;
    work->result = -1;
}
