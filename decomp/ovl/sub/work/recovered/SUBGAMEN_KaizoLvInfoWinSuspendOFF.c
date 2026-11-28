#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_KaizoLvInfoWinSuspendOFF(void)
{
    KaizoLvInfoWinWork *work = (KaizoLvInfoWinWork *)D_006C4028->state;

    work->unk2 = 0;
}
