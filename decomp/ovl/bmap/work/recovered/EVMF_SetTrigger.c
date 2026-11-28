#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern u32 D_00598460[];
extern s32 MSF_MsgSetFlag(s32 msg, u32 flag, s32 on);
extern s32 MSF_MsgTriggerAssign(s32 msg, u32 *triggers);
/* code */
void EVMF_SetTrigger(s32 useTrigger, s32 waitKey)
{
    if (waitKey) {
        MSF_MsgSetFlag(D_0063EE2C, 0x800, 0);
        D_00598460[1] = 0xFFFFFFFF;
    } else {
        D_00598460[1] = 0;
    }
    MSF_MsgSetFlag(D_0063EE2C, 0x20000000, useTrigger ? waitKey : 1);
    MSF_MsgTriggerAssign(D_0063EE2C, D_00598460);
}
