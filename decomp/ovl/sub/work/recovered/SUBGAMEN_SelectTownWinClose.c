#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectTownWinClose(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    work->state = 4;
    if (GLB_DATA->unk22577 != 0) {
        GLB_DATA->unk22D0C[0] = work->pad.unk6;
        GLB_DATA->unk22D0C[1] = work->pad.cursor;
    }
}
