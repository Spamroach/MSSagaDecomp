#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectTechWinSuspendON(void)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    work->unk2 = 1;
}
