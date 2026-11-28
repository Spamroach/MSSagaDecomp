#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005E1C94;
extern u16 D_0059D190[];
extern s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag);
/* code */
/* Selects the event message window position (region flag) from the position table. */
void EVMF_SetWndPos(s32 pos)
{
    MSF_MsgSetRegionFlag(D_005E1C94, D_0059D190[pos]);
}
