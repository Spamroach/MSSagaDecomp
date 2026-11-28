#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_TokushuInfoWinSuspendOFF(void)
{
    TokushuInfoWinWork *work = (TokushuInfoWinWork *)D_006C66D8->state;

    work->unk8 = 0;
}
