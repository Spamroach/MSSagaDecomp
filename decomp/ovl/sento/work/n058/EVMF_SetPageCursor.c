#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005E1C94;
extern s32 MSF_MsgSetFlag(s32 msg, u32 flag, s32 on);
/* code */
/* Turns the page cursor flags of the event message window on or off. */
void EVMF_SetPageCursor(s32 on)
{
    MSF_MsgSetFlag(D_005E1C94, 0x600000, on);
}
