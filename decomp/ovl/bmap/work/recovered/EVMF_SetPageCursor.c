#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern s32 MSF_MsgSetFlag(s32 msg, u32 flag, s32 on);
/* code */
void EVMF_SetPageCursor(s32 on)
{
    MSF_MsgSetFlag(D_0063EE2C, 0x600000, on);
}
