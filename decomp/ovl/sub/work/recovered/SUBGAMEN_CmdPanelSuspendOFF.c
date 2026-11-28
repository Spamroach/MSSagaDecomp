#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_CmdPanelSuspendOFF(void)
{
    CmdPanelWork *work = (CmdPanelWork *)D_006C3ABC->state;

    work->state = 1;
    work->unk1C = 0;
    work->result = -1;
}
