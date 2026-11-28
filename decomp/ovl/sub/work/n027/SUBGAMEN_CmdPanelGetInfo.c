#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct CmdPanelWork { u8 state; u8 unk1; u8 unk2; s8 selCmd; s8 cmdChk[7]; u8 padB; s16 unkC[7]; u8 pad1A[2]; s32 unk1C; s32 result; s32 camera; } CmdPanelWork;
extern Task *D_006C3ABC;
/* code */
/* Reports the result of the command panel: decision (-1 while open) and the selected command. */
void SUBGAMEN_CmdPanelGetInfo(s32 *info)
{
    CmdPanelWork *work = (CmdPanelWork *)D_006C3ABC->state;

    info[0] = work->result;
    info[1] = work->selCmd;
}
