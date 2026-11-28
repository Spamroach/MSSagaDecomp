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
extern void GMENU_WinUpdate(void);
extern u16 GMENU_GetNeedECAP(s32 kind, u16 itemNo);
extern void ECAPW_WinUpdate(void);
extern f32 SWEF_BlurParam_GetBlend(void);
extern s32 MMSF_ApplyItemCount(u16 itemNo, s32 count);
extern s32 func_0056C968(s32 itemNo);
extern s32 func_0056CB70(BmapEcapShopWork *work);
extern void func_0056FD38(BmapEcapShopWork *work, s32 mode);
extern s32 func_0();
/* a second unresolved import at address 0: the original calls a different (void) import here than func_0 */
extern void func_00000000();
/* code */
/* E-CAP item shop: pick an item, confirm, pay with E-CAPs (item 0x37B) and play the blur/sound effect. */
s32 func_0056F958(BmapEcapShopWork *work)
{
    s32 need;
    s32 stat;

    switch (work->state) {
    case 0:
        func_6AA008();
        MSF_MsgOn(work->msgId, work->msgBase);
        if (SNDDRVN_GetPlayFml(0xED) == 1) {
            SNDDRV_ReadAdxData(0xED);
            work->state = 7;
            break;
        }
    show:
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
        func_6A9B10(func_0056C968(work->info.itemNo), NULL);
        func_0((u16)work->info.itemNo);
        if (work->info.result == 1) {
            work->itemNo = work->info.itemNo;
            if (work->itemNo == 0xFFFF) {
                goto close;
            }
            GMENU_WinSuspendON();
            Kakunin2_Open(0, 0x186, 0x110, 3);
            D_00598920[0] = GMENU_GetNeedECAP(work->kind, work->itemNo);
            MSF_MsgOn(work->msgId, work->msgBase + 2);
            work->state = 3;
        } else if (work->info.result == 2) {
        close:
            func_0056FD38(work, 0);
            MSF_MsgOff(work->msgId);
            if (SNDDRVN_GetPlayFml(0xED) == 1) {
                SNDDRV_DelAdxData(0xED);
            }
            work->done = 1;
            work->state = 0;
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
            need = GMENU_GetNeedECAP(work->kind, work->itemNo);
            if ((s8)GLB_DATA->unk7B2[0x37B] >= need) {
                MMSF_ApplyItemCount(work->itemNo, 1);
                MMSF_ApplyItemCount(0x37B, -need);
                if (SNDDRVN_GetPlayFml(0xED) == 1) {
                    SNDDRV_RegistSndData_USR(0xED, 0, 0);
                }
                SNDDRV_StartSound(0xED);
                SWEF_BlurStart(0xF);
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
        if (SWEF_BlurParam_GetBlend() < 1.2f) {
            return 1;
        }
        GMENU_WinUpdate();
        ECAPW_WinUpdate();
        func_00000000(work->itemNo);
        work->state = 5;
    case 5:
        if (SWEF_BlurParam_GetBlend() > 0.05f) {
            return 1;
        }
        SNDDRV_StopSound(0xED);
        work->state = 8;
        break;
    case 8:
        stat = SNDDRV_GetStat(0xED);
        if (stat == 1 || stat == 2) {
            return 1;
        }
        D_00598920[0] = work->itemNo;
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
    case 7:
        if (SNDDRV_ReadAdxDataEndChk() != 0) {
            goto show;
        }
        break;
    }
    return 1;
}
