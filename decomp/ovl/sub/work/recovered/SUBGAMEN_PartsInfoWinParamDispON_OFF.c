#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_PartsInfoWinParamDispON_OFF(u8 on)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    work->unk34 = on;
}
