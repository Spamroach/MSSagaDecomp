#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_CharaPanelClose(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    work->state = 5;
}
