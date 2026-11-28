#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005E1C94;
extern s16 D_005E1CA0[1];
extern s32 MSF_MsgSetFlag(s32 msg, u32 flag, s32 on);
extern void MSF_MsgReqOff(s32 id);
/* code */
/* Closes the event message window (requesting the close animation when animate is set) and resets its state. */
void EVMF_DelMsg(s32 animate)
{
    MSF_MsgSetFlag(D_005E1C94, 0x10000, animate == 0);
    if (animate) {
        MSF_MsgReqOff(D_005E1C94);
    }
    D_005E1CA0[D_005E1C94] = 0;
}
