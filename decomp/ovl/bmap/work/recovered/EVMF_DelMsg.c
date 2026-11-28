#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern s16 D_0063EE38[1];
extern s32 MSF_MsgSetFlag(s32 msg, u32 flag, s32 on);
extern void MSF_MsgReqOff(s32 id);
/* code */
void EVMF_DelMsg(s32 animate)
{
    MSF_MsgSetFlag(D_0063EE2C, 0x10000, animate == 0);
    if (animate) {
        MSF_MsgReqOff(D_0063EE2C);
    }
    D_0063EE38[D_0063EE2C] = 0;
}
