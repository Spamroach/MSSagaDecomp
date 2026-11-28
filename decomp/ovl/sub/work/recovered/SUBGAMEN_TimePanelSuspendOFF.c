#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_TimePanelSuspendOFF(void)
{
    TimePanelWork *work = (TimePanelWork *)D_006C6628->state;

    work->unk4 = 0;
}
