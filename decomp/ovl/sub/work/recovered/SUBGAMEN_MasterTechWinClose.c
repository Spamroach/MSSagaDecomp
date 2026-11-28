#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_MasterTechWinClose(void)
{
    MasterTechWinWork *work = (MasterTechWinWork *)D_006C42E0->state;

    work->state = 4;
}
