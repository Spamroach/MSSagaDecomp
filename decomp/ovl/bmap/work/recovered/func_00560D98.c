#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern f32 MSF_MsgSetSpeed(s32 msg, f32 speed);
extern s32 MSF_MsgSetFade(s32 msg, s32 fadeIn, f32 time);
extern s32 MSF_MsgSetFlag(s32 msg, u32 flag, s32 on);
extern s32 MSF_MsgGetTrigger(s32 msg, u32 no);
extern s32 MSF_MsgTriggerAutoOn(s32 msg, s32 mask, s16 on);
extern s32 MSF_MsgSetOffset(s32 msg, s16 x, s16 y, s16 w, s16 h);
extern s32 MSF_MsgSetSpaceSize(s32 msg, s32 xSpace, s32 ySpace);
/* code */
void func_00560D98(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade)
{
    s32 autoOn = 0;

    MSF_MsgSetSpeed(D_0063EE2C, speed);
    MSF_MsgSetFade(D_0063EE2C, 1, fade);
    MSF_MsgSetFade(D_0063EE2C, 0, fade);
    MSF_MsgSetFlag(D_0063EE2C, 0xC0100C00, flagOn);
    if (MSF_MsgGetTrigger(D_0063EE2C, 1) == 0) {
        MSF_MsgSetFlag(D_0063EE2C, 0x800, 1);
    }
    MSF_MsgSetFlag(D_0063EE2C, 0x20000000, waitKey);
    MSF_MsgSetFlag(D_0063EE2C, 0x2000, waitKey == 0);
    if (fade != 0.0f) {
        MSF_MsgSetFlag(D_0063EE2C, 0x20000000, 0);
        autoOn = 1;
    }
    MSF_MsgTriggerAutoOn(D_0063EE2C, 3, autoOn);
    MSF_MsgSetOffset(D_0063EE2C, -1, -1, -1, offset);
    MSF_MsgSetSpaceSize(D_0063EE2C, 6, 12);
    MSF_MsgSetFlag(D_0063EE2C, 0x10000, 0);
}
