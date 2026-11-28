#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_MasterChargeWinSuspendOFF(void)
{
    MasterChargeWinWork *work = (MasterChargeWinWork *)D_006C41D8->state;

    work->closing = 0;
}
