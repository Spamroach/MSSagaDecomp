#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinInfo { s32 result; s32 itemNo; s32 locked; } GmenuWinInfo;
typedef struct BmapEcapShopWork { s16 done; s16 state; s16 kind; u8 pad6[2]; u16 itemNo; u16 flags; GmenuWinInfo info; u8 pad18[0x14]; s32 msgId; s32 msgBase; s32 unk34; } BmapEcapShopWork;
extern s32 D_00598920[];
extern s32 MSF_MsgGetStatus(s32 id);
extern s32 MSF_MsgOff(s32 id);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgSetFlag(s32 id, u32 flag, s32 arg2);
extern s32 Kakunin2_Close(void);
extern s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg);
extern void GMENU_WinGetInfo(GmenuWinInfo *info);
extern void GMENU_WinSuspendON(void);
extern void GMENU_WinDispON_OFF(s32 chara);
extern void GMENU_WinUpdate(void);
extern void ECAPW_WinOpen(u16 itemNo);
extern void ECAPW_WinClose(void);
extern s32 ESEF_ScreenEffectQuery(s32 id);
extern s32 ESEF_ScreenEffectStart(s32 id);
extern s32 MMSF_ApplyItemCount(u16 itemNo, s32 count);
extern s32 func_0056CB70(BmapEcapShopWork *work);
extern void func_0056FD38(BmapEcapShopWork *work, s32 mode);
extern s32 func_0056FE50(BmapEcapShopWork *work);
/* code */
/* E-CAP exchange shop (MS upgrade with item 0x37C): pick an item, confirm, pay and play the effect. */
s32 func_0056F618(BmapEcapShopWork *work)
{
    s32 cost;

    switch (work->state) {
    case 0:
        func_6AA008();
        MSF_MsgOn(work->msgId, work->msgBase);
        MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
        work->state = 1;
        break;
    case 1:
        if (MSF_MsgGetStatus(work->msgId) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->msgId, 0x20600000, 0);
        func_6A97A0(-1, NULL);
        func_0056FD38(work, 1);
        MSF_MsgOn(work->msgId, work->msgBase + 1);
        work->state = 2;
        break;
    case 2:
        GMENU_WinGetInfo(&work->info);
        func_6A9B10(0x65, NULL);
        if (work->info.result == 1) {
            if (work->info.locked < 0) {
                GMENU_WinSuspendON();
                MSF_MsgOn(work->msgId, work->msgBase + 5);
                MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
                work->state = 6;
                break;
            }
            work->itemNo = work->info.itemNo;
            if (work->itemNo == 0xFFFF) {
                goto close;
            }
            GMENU_WinSuspendON();
            Kakunin2_Open(0, 0x186, 0x110, 3);
            MSF_MsgOn(work->msgId, work->msgBase + 2);
            work->state = 3;
        } else if (work->info.result == 2) {
        close:
            func_0056FD38(work, 0);
            MSF_MsgOff(work->msgId);
            work->state = 0;
            work->done = 1;
            return 0;
        } else {
            return 1;
        }
        break;
    case 3:
        if (func_0056CB70(work) == 0) {
            break;
        }
        if (work->info.result == 1) {
            if ((s8)GLB_DATA->unk7B2[0x37C] != 0) {
                cost = func_0056FE50(work);
                MMSF_ApplyItemCount(work->itemNo, -cost);
                MMSF_ApplyItemCount(0x37C, -1);
                ESEF_ScreenEffectStart(0xB);
                work->state = 4;
            } else {
                MSF_MsgOn(work->msgId, work->msgBase + 4);
                MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
                work->state = 6;
            }
        } else if (work->info.result == 2) {
        reselect:
            MSF_MsgOn(work->msgId, work->msgBase + 1);
            func_0056FD38(work, 3);
            work->state = 2;
        }
        Kakunin2_Close();
        return 1;
    case 4:
        if (ESEF_ScreenEffectQuery(0xB) != 0) {
            return 1;
        }
        func_6AA008();
        GMENU_WinDispON_OFF(0);
        ECAPW_WinClose();
        MSF_MsgOff(work->msgId);
        work->state = 5;
        work->flags |= 0x8000;
        break;
    case 5:
        if (work->flags & 0x8000) {
            return 1;
        }
        func_6A97A0(-1, NULL);
        GMENU_WinDispON_OFF(1);
        ECAPW_WinOpen(0x37C);
        GMENU_WinUpdate();
        func_6A9B10(0x65, NULL);
        D_00598920[0] = work->unk34;
        MSF_MsgOn(work->msgId, work->msgBase + 3);
        MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
        work->state = 6;
        break;
    case 6:
        if (MSF_MsgGetStatus(work->msgId) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->msgId, 0x20600000, 0);
        goto reselect;
    }
    return 1;
}
