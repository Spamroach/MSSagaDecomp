#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_PilotInfoWinClose(void)
{
    PilotInfoWinWork *work = (PilotInfoWinWork *)D_006C3AB0->state;

    work->state = 4;
}
