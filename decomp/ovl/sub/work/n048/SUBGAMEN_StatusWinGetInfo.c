#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct StatusWinWork { u8 state; u8 member; u8 page; u8 paramDisp; s32 result; } StatusWinWork;
extern Task *D_006C53E8;
/* code */
/* Returns the result code, current page and current party member of the status window. */
void SUBGAMEN_StatusWinGetInfo(s32 *info)
{
    StatusWinWork *work;

    work = (StatusWinWork *)D_006C53E8->state;
    info[0] = work->result;
    info[1] = work->page;
    info[2] = work->member;
}
