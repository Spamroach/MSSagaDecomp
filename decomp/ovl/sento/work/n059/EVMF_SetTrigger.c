#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005E1C94;
extern u32 D_0059DDD8[];
extern s32 MSF_MsgSetFlag(s32 msg, u32 flag, s32 on);
extern s32 MSF_MsgTriggerAssign(s32 msg, u32 *triggers);
/* code */
/* Sets whether the event message waits for a button trigger (and whether it auto-advances) and assigns the trigger table. */
void EVMF_SetTrigger(s32 useTrigger, s32 waitKey)
{
    if (waitKey) {
        MSF_MsgSetFlag(D_005E1C94, 0x800, 0);
        D_0059DDD8[1] = 0xFFFFFFFF;
    } else {
        D_0059DDD8[1] = 0;
    }
    MSF_MsgSetFlag(D_005E1C94, 0x20000000, useTrigger ? waitKey : 1);
    MSF_MsgTriggerAssign(D_005E1C94, D_0059DDD8);
}
