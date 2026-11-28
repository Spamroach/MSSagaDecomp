#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_BGClose(void)
{
    SubBgWork *work = (SubBgWork *)D_006C53EC->state;

    work->state = 4;
}
