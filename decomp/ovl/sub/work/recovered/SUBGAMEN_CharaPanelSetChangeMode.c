#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_CharaPanelSetChangeMode(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    work->changeMode = 1;
}
