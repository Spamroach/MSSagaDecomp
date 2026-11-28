#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectCharaWinSuspendON(void)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;

    work->unk18 = 1;
}
