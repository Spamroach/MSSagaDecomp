#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_MSInfoWinClose(void)
{
    MSInfoWinWork *work = (MSInfoWinWork *)D_006C43E8->state;

    work->state = 4;
}
