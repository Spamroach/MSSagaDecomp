#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_MasterTechWinSuspendOFF(void)
{
    MasterTechWinWork *work = (MasterTechWinWork *)D_006C42E0->state;

    work->closing = 0;
}
