#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectTechWinSuspendOFF(void)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    work->state = 1;
    work->unk2 = 0;
    work->result = -1;
}
