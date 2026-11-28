#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectItemWinSuspendOFF(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->state = 1;
    work->closing = 0;
    work->result = -1;
}
