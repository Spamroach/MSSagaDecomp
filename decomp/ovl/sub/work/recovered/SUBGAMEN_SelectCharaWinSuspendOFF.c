#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectCharaWinSuspendOFF(void)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;

    work->state = 1;
    work->unk18 = 0;
    work->result = -1;
}
