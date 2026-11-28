#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_MSWinSuspendON(void)
{
    MSWinWork *work = (MSWinWork *)D_006C43F0->state;

    work->closing = 1;
}
