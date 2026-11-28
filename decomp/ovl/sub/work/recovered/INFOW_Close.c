#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void INFOW_Close(void)
{
    InfowWork *work = (InfowWork *)D_006C3EC8->state;

    work->state = 2;
}
