#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00598BC8[];
extern u8 D_005A4CB8[];
extern void MSF_MsgCreate(s32 id, s32 arg1, void *buf, s32 arg3);
extern void MSF_MsgSetInsertCallBack(s32 id, void *func);
extern void MSF_MsgSetAnimCallBack_Wnd(s32 id, void *func);
extern void MSF_MsgSetAnimCallBack_Pgcur(s32 id, void *func);
extern s32 MSF_MsgSetFlag(s32 id, u32 flag, s32 arg2);
extern void MSF_MsgAdd(s32 id, s32 msg, s32 arg2);
extern void MSF_MsgSetSpaceSize(s32 id, s32 w, s32 h);
extern void MSF_MsgSetSpkColor(s32 id, void *colors);
extern void MSF_MsgSetRegion(s32 id, s32 x, s32 y, s32 w, s32 h);
extern void MSF_MsgSetRegionFlag(s32 id, s32 flag);
extern s32 EVMF_GetMsgAddr(s32 *sysMsg);
extern void func_0056F430(void);
extern void EVMF_MsgAnimCallBack(void);
extern void EVMF_MsgAnimCallBack_Pgcur(void);
extern void MNMF_MapMenuMsgSpeed(void);
/* code */
/* Creates message window 1 for the map menu: callbacks, flags, the two message files, speed, colours and region. */
void MNMF_MapMenuMsgInit(void)
{
    s32 sysMsg;
    s32 msg;

    MSF_MsgCreate(1, 0, D_00598BC8, 0);
    MSF_MsgSetInsertCallBack(1, func_0056F430);
    MSF_MsgSetAnimCallBack_Wnd(1, EVMF_MsgAnimCallBack);
    MSF_MsgSetAnimCallBack_Pgcur(1, EVMF_MsgAnimCallBack_Pgcur);
    MSF_MsgSetFlag(1, 0x20800000, 0);
    msg = EVMF_GetMsgAddr(&sysMsg);
    MSF_MsgAdd(1, sysMsg, 1);
    MSF_MsgAdd(1, msg, 1);
    MSF_MsgSetSpaceSize(1, 6, 12);
    MNMF_MapMenuMsgSpeed();
    MSF_MsgSetSpkColor(1, D_005A4CB8);
    MSF_MsgSetRegion(1, 0x1C, 0x12, 0x1C8, 0x19C);
    MSF_MsgSetRegionFlag(1, 0x2400);
}
