#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SobiSetUpWinChangeChara(u8 memberNo)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->unk2 = memberNo;
}
