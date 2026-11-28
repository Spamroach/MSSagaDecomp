#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C53E8;
/* code */
/* Returns the result code, current page and current party member of the status window. */
void SUBGAMEN_StatusWinGetInfo(s32 *info)
{
    StatusWinWork *work;

    work = (StatusWinWork *)D_006C53E8->state;
    info[0] = work->unk4;
    info[1] = work->unk2;
    info[2] = work->memberNo;
}
