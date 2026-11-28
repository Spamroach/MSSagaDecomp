#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_KakuninWinClose(void)
{
    KakuninWinWork *work = (KakuninWinWork *)D_006A7EE8->state;

    work->state = 4;
}
