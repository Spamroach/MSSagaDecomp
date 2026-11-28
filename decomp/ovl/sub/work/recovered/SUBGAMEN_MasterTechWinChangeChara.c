#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_MasterTechWinChangeChara(u8 chara)
{
    MasterTechWinWork *work = (MasterTechWinWork *)D_006C42E0->state;

    work->chara = chara;
}
