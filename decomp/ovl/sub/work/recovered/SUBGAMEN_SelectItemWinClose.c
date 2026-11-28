#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectItemWinClose(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->state = 4;
    if (GLB_DATA->unk22577 != 0) {
        GLB_DATA->unk22CEC[0] = work->pad.unk6;
        GLB_DATA->unk22CEC[1] = work->pad.cursor;
    }
}
