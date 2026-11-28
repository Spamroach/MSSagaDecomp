#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_CmdPanelSuspendON(void)
{
    CmdPanelWork *work = (CmdPanelWork *)D_006C3ABC->state;

    work->unk1C = 1;
}
