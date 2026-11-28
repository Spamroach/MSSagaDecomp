#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_0059CADC;
extern s32 D_005E1C94;
extern s16 D_005E1CA0[1];
extern f32 EVMA_msg_speed[];
extern void func_00554920(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade);
extern void func_00554A70(s32 msgNo, s32 wndType, s32 isSystem);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgGetStatus(s32 id);
/* code */
/* Event step: opens message msgNo at the configured text speed, then waits until it is closed; returns 0 when done, 1 while busy. */
s32 EVMF_SetMsg(s32 msgNo)
{
    switch (D_005E1CA0[D_005E1C94]) {
    case 0:
        D_0059CADC = -1;
        func_00554920(0, 1, 20, EVMA_msg_speed[*(u8 *)0x01FFF573], 0.0f);
        func_00554A70(msgNo, -1, 1);
        MSF_MsgOn(D_005E1C94, msgNo);
        D_005E1CA0[D_005E1C94]++;
        break;
    case 1:
        if (MSF_MsgGetStatus(D_005E1C94) == 0) {
            D_0059CADC = -1;
            D_005E1CA0[D_005E1C94] = 0;
            return 0;
        }
        break;
    }
    return 1;
}
