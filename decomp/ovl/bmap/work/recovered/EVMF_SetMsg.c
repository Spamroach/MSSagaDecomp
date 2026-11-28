#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00597164;
extern s32 D_0063EE2C;
extern s16 D_0063EE38[1];
extern f32 EVMA_msg_speed[];
extern void func_00560D98(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade);
extern void func_00560EE8(s32 msgNo, s32 wndType, s32 isSystem);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgGetStatus(s32 id);
/* code */
s32 EVMF_SetMsg(s32 msgNo)
{
    switch (D_0063EE38[D_0063EE2C]) {
    case 0:
        D_00597164 = -1;
        func_00560D98(0, 1, 20, EVMA_msg_speed[*(u8 *)0x01FFF573], 0.0f);
        func_00560EE8(msgNo, -1, 1);
        MSF_MsgOn(D_0063EE2C, msgNo);
        D_0063EE38[D_0063EE2C]++;
        break;
    case 1:
        if (MSF_MsgGetStatus(D_0063EE2C) == 0) {
            D_00597164 = -1;
            D_0063EE38[D_0063EE2C] = 0;
            return 0;
        }
        break;
    }
    return 1;
}
