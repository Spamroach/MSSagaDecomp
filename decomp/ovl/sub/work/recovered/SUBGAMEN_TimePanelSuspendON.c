#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_TimePanelSuspendON(void)
{
    TimePanelWork *work = (TimePanelWork *)D_006C6628->state;

    work->unk4 = 1;
}
