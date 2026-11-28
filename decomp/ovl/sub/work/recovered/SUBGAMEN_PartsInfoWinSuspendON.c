#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_PartsInfoWinSuspendON(void)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    work->unk2 = 1;
}
