#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_CharaPanelSuspendOFF(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    work->state = 1;
    work->unk14 = 0;
    work->unk1C = -1;
}
