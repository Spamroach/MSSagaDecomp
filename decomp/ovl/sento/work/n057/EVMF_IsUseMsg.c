#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern s16 D_0059CAD0[2];
extern s16 D_0059CAD8[2];
extern PsDecHeader D_0059CAE8;
extern void *D_0059CDC4;
extern void *D_0059D018[8];
extern u8 D_0059D170[];
extern u16 D_0059D190[];
extern u8 D_0059D1B8[];
extern u8 D_0059CFA8[];
extern u8 D_005CC6D8[];
extern u8 D_005E1CB0[0x4000];
extern u8 D_005E5CB0[0x4000];
extern u8 D_005EC378[];
extern u8 D_005EC3E0[];
extern void *func_005557F8(MrgArchive *archive, s32 index);
extern s32 func_00554C18(s32 arg0, s32 arg1, u32 kind, s32 idx, void **out);
extern void func_00554DB0(s32 arg0, s32 arg1, s32 value);
extern void func_00554DD0(s32 arg0, s32 arg1, s32 pause);
extern s16 EVMF_MsgAnimCallBack(s32 msg, s32 mode, s16 result);
extern s32 EVMF_MsgAnimCallBack_Pgcur(s32 msg, s32 mode);
extern s32 EVMF_MsgAnimCallBack_Edcur(s32 msg, s32 mode);
extern s32 MSF_MsgCreate(s32 id, s32 arg1, void *buf, s32 arg3);
extern void MSF_MsgSetInsertCallBack(s32 id, void *func);
extern void MSF_MsgSetSelectCallBack(s32 id, void *func);
extern void MSF_MsgSetPakCallBack(s32 id, void *func);
extern void MSF_MsgSetAnimCallBack_Wnd(s32 id, void *func);
extern void MSF_MsgSetAnimCallBack_Pgcur(s32 id, void *func);
extern void MSF_MsgSetAnimCallBack_Edcur(s32 id, void *func);
extern void MSF_MsgSetSpkColor(s32 id, void *colors);
extern void MSF_MsgSetRegion(s32 id, s32 x, s32 y, s32 w, s32 h);
extern s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag);
extern s32 MSF_MsgAdd(s32 id, void *msgData, s32 arg2);
extern void MSF_SetupForm(void *form, void *def, void *work, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
/* code */
/* Waits for the message files to load, then unpacks the system messages and creates the message window and form; 0 while still loading. */
s32 EVMF_IsUseMsg(void)
{
    s32 i;
    s32 id;
    s32 handle;
    u8 *sysFile;

    for (i = 0; i < 2; i++) {
        if (D_0059CAD8[i] >= 0) {
            if (DISC_ReadEndChk(D_0059CAD8[i]) != 1) {
                return 0;
            }
            D_0059CAD8[i] = -1;
        }
    }
    handle = FIFO_GetMemory(0xCB21, D_0059CAE8.size);
    FIFO_LockMemory(handle);
    sysFile = FIFO_GetAddress(handle);
    PS_DecSlide(sysFile, &D_0059CAE8);
    D_0059CDC4 = func_005557F8((MrgArchive *)sysFile, 0);
    D_0059D018[1] = func_005557F8((MrgArchive *)sysFile, 1);
    D_0059D018[7] = func_005557F8((MrgArchive *)sysFile, 2);
    for (id = 0; id < 1; id++) {
        if (MSF_MsgCreate(id, 0, D_0059D170, 0) < 0) {
            continue;
        }
        MSF_MsgSetInsertCallBack(id, func_00554C18);
        MSF_MsgSetSelectCallBack(id, func_00554DB0);
        MSF_MsgSetPakCallBack(id, func_00554DD0);
        MSF_MsgSetAnimCallBack_Wnd(id, EVMF_MsgAnimCallBack);
        MSF_MsgSetAnimCallBack_Pgcur(id, EVMF_MsgAnimCallBack_Pgcur);
        MSF_MsgSetAnimCallBack_Edcur(id, EVMF_MsgAnimCallBack_Edcur);
        MSF_MsgSetSpkColor(id, D_005CC6D8);
        MSF_MsgSetRegion(id, 8, 0x10, 0x1F0, 0x1A0);
        MSF_MsgSetRegionFlag(id, D_0059D190[1]);
        MSF_MsgAdd(id, func_005557F8((MrgArchive *)D_0059D1B8, 0), 1);
        if (D_0059CAD0[0] >= 0) {
            MSF_MsgAdd(id, func_005557F8((MrgArchive *)D_005E1CB0, 0), 1);
        }
        if (D_0059CAD0[1] >= 0) {
            MSF_MsgAdd(id, func_005557F8((MrgArchive *)D_005E5CB0, 0), 1);
        }
    }
    MSF_SetupForm(D_005EC3E0, D_0059CFA8, D_005EC378, 3, 0, 0x120, 1, 1);
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
    return 1;
}
