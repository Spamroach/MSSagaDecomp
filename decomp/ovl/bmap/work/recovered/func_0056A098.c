#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[4]; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
typedef struct BmapMsgParam { u16 no; u16 arg; } BmapMsgParam;
typedef struct BmapMsgParam32 { s32 no; s32 arg; } BmapMsgParam32;
extern s32 func_0056CBE8(MnmfMapMenuWork *work);
extern s32 func_0056CCE8(MnmfMapMenuWork *work);
extern void func_0056CE88(MnmfMapMenuWork *work);
extern void func_0056D478(MnmfMapMenuWork *work);
extern void func_0056D4A8(MnmfMapMenuWork *work);
extern void func_0056D4D8(MnmfMapMenuWork *work);
extern void func_0056D508(MnmfMapMenuWork *work);
extern s16 func_0056D8A8(s16 pilot);
extern s32 func_0056DB90(s16 chara);
extern s32 func_0056F158(s16 ms);
extern void func_0056F1A8(s16 pilot, s16 ms);
extern s32 func_0056F1F0(s16 pilot);
extern void func_6BDB50(s32 msg, BmapMsgParam *param);
extern void func_6BDBD8(void);
extern void func_6BDBF8(s32 *result);
extern void func_6BE020(s32 msg, BmapMsgParam32 *param);
extern void func_6BE0D0(void);
extern void func_6BE0F0(s32 *result);
extern s32 MSList_Bright(s32 bright);
extern void MSList_Close(void);
extern s32 MSList_Suspend(s32 suspend);
extern s32 MSList_Open(s32 list, s32 arg1, s32 arg2);
extern s32 PilotList_Bright(s32 bright);
extern void PilotList_Close(void);
extern s32 PilotList_Disp(s32 disp);
extern void PilotList_Refresh(void);
extern void PilotList_Suspend(s32 suspend);
extern s32 ShopMenu_Disp(s32 disp);
extern s32 ShopMenu_Refresh(void);
extern void TMENU_StatusWinOpen(s32 chara);
extern void TMENU_StatusWinClose(void);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgOff(s32 id);
extern s32 MSF_MsgSetFlag(s32 id, u32 flag, s32 arg2);
extern s32 MSF_MsgGetStatus(s32 id);
extern void FMAP_MsReload(void);
extern s32 FMAP_chkMsReloadIsEnd(void);
extern s32 D_00598920[];
extern s32 D_00657078;
/* code */
/* Map menu pilot list step: pick a pilot, then an MS to put it in (swap pilots between MS, reloading models if needed). */
s32 func_0056A098(MnmfMapMenuWork *work)
{
    BmapMsgParam pilotParam;
    BmapMsgParam msParam;
    BmapMsgParam32 swapParam;
    register s32 swapResult __asm__("$17");
    register s32 *selection __asm__("$5");
    register s32 msgBase __asm__("$4");
    s32 selectedPilot;
    s32 pilot;
    s32 result;
    s32 msg;
    s16 pilotMs;

    switch (work->step) {
    case 0:
        if (func_0056CCE8(work) == 0) {
            break;
        }
        result = work->unk20;
        if (result == 1) {
            work->unk10 = work->unk24;
            if (work->unk28 < 0) {
                PilotList_Bright(50);
                pilotParam.no = work->unk10;
                pilotParam.arg = 0xFFFF;
                func_6BDB50(0x28, &pilotParam);
                work->step = 6;
            } else {
                MSList_Open(4, work->unk10, 3);
                PilotList_Disp(0);
                MSF_MsgOn(work->unk44, work->unk48 + 12);
                work->step = 2;
            }
        } else if (result == 2) {
            PilotList_Close();
            work->mode = result;
            work->step = 0;
            return 1;
        } else if (result == 3) {
            work->unk10 = work->unk24;
            TMENU_StatusWinOpen(func_0056D8A8(work->unk10));
            func_0056D508(work);
            work->unk40 |= 0x400;
        status_open:
            work->step = 1;
            ShopMenu_Disp(0);
            MSF_MsgOff(work->unk44);
            return 1;
        } else {
            return 1;
        }
        break;
    case 6:
        func_6BDBF8(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BDBD8();
            PilotList_Bright(100);
            PilotList_Suspend(0);
            work->step = 0;
            break;
        }
        return 1;
    case 1:
        func_0056CE88(work);
        if (work->unk20 != 2) {
            return 1;
        }
        TMENU_StatusWinClose();
        work->unk40 &= ~0x400;
    list_resume:
        ShopMenu_Disp(1);
        ShopMenu_Refresh();
        if (work->unk40 & 0x800) {
            work->unk40 &= ~0x800;
            func_0056D478(work);
            work->step = 2;
            msg = 12;
            goto msg_on;
        } else {
        pilot_resume:
            func_0056D4D8(work);
            work->step = 0;
            msg = (work->unk42 & 0x10) ? 11 : 10;
            goto msg_on;
        }
    case 2:
        if (func_0056CBE8(work) == 0) {
            break;
        }
        if (work->unk20 == 1) {
            work->unkE = work->unk24;
            if (work->unk28 < 0) {
                MSList_Bright(50);
                msParam.no = work->unkE;
                msParam.arg = 0xFFFF;
                func_6BDB50(0x29, &msParam);
                work->step = 7;
                break;
            }
            work->unk50 = func_0056F158(work->unkE);
            if (work->unk50 == -1) {
                if (work->unkE < 0 && func_0056F1F0(work->unk10) != 0) {
                    MSList_Bright(50);
                    swapParam.no = work->unkE;
                    swapParam.arg = 0xFFFF;
                    func_6BE020(0x23, &swapParam);
                    work->step = 4;
                    break;
                }
            swap:
                work->unk42 |= 0x10;
                if (func_0056DB90(work->unk10) == 0) {
                    work->unk4E = 1;
                }
                if (func_0056DB90(work->unkE) == 0) {
                    work->unk4E = 1;
                }
                swapResult = func_0056F1A8(work->unk10, work->unkE);
                if (work->unk4E != 0 && work->map == 2) {
                    FMAP_MsReload();
                    pilot = work->unk10;
                } else {
                    PilotList_Refresh();
                    MSList_Close();
                    PilotList_Disp(1);
                    pilot = work->unk10;
                }
                __asm__ ("" : : "r"(swapResult));
                selection = D_00598920;
                __asm__ ("" : "+r"(selection));
                D_00598920[0] = pilot;
                __asm__ ("" : : "r"(selection));
                /* Fetch the selected pilot between forming and writing the message address. */
                msg = 13;
                __asm__ ("lui %0, %%hi(D_00657078)" : "=r"(msgBase) : "r"(msg));
                __asm__ ("lh %0, %1" : "=r"(selectedPilot) : "m"(work->unk10), "r"(msgBase));
                __asm__ volatile ("sw %0, %%lo(D_00657078)(%1)" : : "r"(msg), "r"(msgBase) : "memory");
                selection[1] = selectedPilot;
            } else {
                msg = 14;
            }
            if (work->unk4E != 0) {
                work->step = 5;
            } else {
                MSF_MsgOn(work->unk44, work->unk48 + msg);
                work->step = 3;
            }
            MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
            return 1;
        } else if (work->unk20 == 2) {
            MSList_Close();
            goto list_resume;
        } else if (work->unk20 == 3) {
            work->unkE = work->unk24;
            TMENU_StatusWinOpen(work->unkE);
            work->step = 1;
            func_0056D4A8(work);
            work->unk40 |= 0x800;
            goto status_open;
        }
        return 1;
    case 7:
        func_6BDBF8(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BDBD8();
            MSList_Bright(100);
            MSList_Suspend(0);
            work->step = 2;
            break;
        }
        return 1;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
        if (work->unk50 == -1) {
            goto pilot_resume;
        }
        MSList_Suspend(0);
        work->step = 2;
        msg = 12;
    msg_on:
        MSF_MsgOn(work->unk44, work->unk48 + msg);
        return 1;
    case 4:
        func_6BE0F0(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BE0D0();
            MSList_Bright(100);
            if (work->unk20 == 1) {
                goto swap;
            }
            MSList_Suspend(0);
            work->step = 2;
            break;
        }
        return 1;
    case 5:
        if (FMAP_chkMsReloadIsEnd() == 0) {
            return 1;
        }
        work->unk4E = 0;
        PilotList_Refresh();
        MSList_Close();
        PilotList_Disp(1);
        MSF_MsgOn(work->unk44, work->unk48 + D_00657078);
        work->step = 3;
        break;
    }
    return 1;
}
