#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; s16 unk10; u8 pad12[4]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
typedef struct BmapShopMsgTbl { s16 *msg; s32 unk4; } BmapShopMsgTbl;
extern BmapShopMsgTbl D_00598FA8[];
extern s32 MSList_Bright(s32 bright);
extern void MSList_Close(void);
extern s32 MSList_Suspend(s32 suspend);
extern s32 MSList_ButtonMode(s32 mode);
extern void PartsList_Open(s16 slot, s16 chara, s32 mode);
extern void PartsList_Close(void);
extern void PartsList_SetBright(s32 bright);
extern s32 PartsList_GetSelectItem(void);
extern s32 PartsInfoPanel_Suspend(s32 suspend);
extern void FMAP_TaskDispOff(void);
extern void FMAP_TaskDispOn(void);
extern void FMAP_TaskSleepOn(void);
extern void FMAP_TaskSleepOff(void);
extern void FMAP_MsFree(void);
extern void FMAP_MsReload(void);
extern s32 FMAP_chkMsReloadIsEnd(void);
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern s32 ShopMenu_Disp(s32 disp);
extern s32 ShopMenu_Refresh(void);
extern void SosaGuide_Open(s32 mode);
extern void SosaGuide_Close(void);
extern void TMENU_StatusWinOpen(s32 chara);
extern void TMENU_StatusWinClose(void);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgOff(s32 id);
extern s32 ESEF_LFilterSetDispChunk(s32 chunk);
extern void MSDispWindow_Refresh(void);
typedef struct BmapMsgParam { u16 no; u16 arg; } BmapMsgParam;
extern void func_6BDB50(s32 msg, BmapMsgParam *param);
extern void func_6BDBD8(void);
extern void func_6BDBF8(s32 *result);
extern void func_6BE020(s32 msg, BmapMsgParam *param);
extern void func_6BE0D0(void);
extern void func_6BE0F0(s32 *result);
extern void func_6AE808(s32 chara, s32 x, s32 y, s32 suspend);
extern void func_6ACFE0(s32 chara, s32 x, s32 y, u8 mode);
extern void func_6AE930(s32 *result);
extern void func_6AE8D8(s32 chara);
extern void func_6AD0E0(s32 chara);
extern void func_6AEB50(void);
extern void func_6AEB68(void);
extern void func_6AEB98(void);
extern void func_6AD0F8(void);
extern void func_6AD110(void);
extern void func_6AD128(void);
extern void func_00569140(BmapPartsShopWork *work, s32 arg1, s32 itemNo);
extern s32 func_0056C968(s32 itemNo);
extern s32 func_0056CBE8(BmapPartsShopWork *work);
extern void func_0056CE88(BmapPartsShopWork *work);
extern void func_0056CFD0(BmapPartsShopWork *work);
extern s32 func_0056D030(BmapPartsShopWork *work);
extern s32 func_0056D0B0(BmapPartsShopWork *work);
extern s32 func_0056D178(BmapPartsShopWork *work);
extern void func_0056D370(BmapPartsShopWork *work, s32 on);
extern void func_0056D3C8(BmapPartsShopWork *work);
extern void func_0056D408(BmapPartsShopWork *work);
extern void func_0056D478(BmapPartsShopWork *work);
extern void func_0056D4A8(BmapPartsShopWork *work);
extern void func_0056D638(BmapPartsShopWork *work);
extern s32 func_0056DEE8(s32 chara, s32 slot, s32 itemNo, u16 *buf);
extern s32 func_0056E1C8(BmapPartsShopWork *work, s32 chara, s32 slot, s32 itemNo, u16 *buf, s32 arg5, s32 arg6, s32 arg7);
extern void func_0056E680(BmapPartsShopWork *work);
extern void func_0056ED10(s32 chara, s32 slot, s32 itemNo);
extern s32 func_0();
/* code */
/* Weapon shop state machine: pick a unit, open its weapon list and change its weapons. */
s32 func_005699B0(BmapPartsShopWork *work)
{
    BmapMsgParam param;
    s32 ofs;

    switch (work->state) {
    case 0:
        if (func_0056CBE8(work)) {
            s32 result = work->result;
            if (result == 1) {
                work->chara = work->cursor;
                if (work->cancel < 0) {
                    MSList_Bright(50);
                    param.no = work->chara;
                    param.arg = 0xFFFF;
                    func_6BDB50(0x26, &param);
                    work->state = 9;
                } else {
                    SWEF_FadeOut(0x30, 1, 0);
                    work->state = 2;
                }
            } else if (result == 2) {
                MSList_Close();
                work->unk0 = result;
                work->state = 0;
                return 1;
            } else if (result == 3) {
                work->chara = work->cursor;
                TMENU_StatusWinOpen(work->chara);
                work->state = 1;
            msgoff:
                func_0056D4A8(work);
                ShopMenu_Disp(0);
                MSF_MsgOff(work->msgId);
                return 1;
            } else {
                return 1;
            }
        }
        break;
    case 9:
        func_6BDBF8(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        func_6BDBD8();
        MSList_Bright(100);
        goto resume;
    case 1:
        func_0056CE88(work);
        if (work->result == 2) {
            TMENU_StatusWinClose();
            work->state = 0;
            func_0056D478(work);
        msgon:
            ShopMenu_Disp(1);
            ShopMenu_Refresh();
            ofs = (work->flags2 & 4) ? 7 : 6;
            MSF_MsgOn(work->msgId, work->msgBase + ofs);
        }
        return 1;
    case 2:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        FMAP_TaskDispOff();
        func_0(work->chara, 3);
        func_0(1);
        func_0056D370(work, 1);
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(0);
        func_6A9B10(0x43, NULL);
        work->state = 3;
        goto msgoff;
    case 3:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        func_0(0);
        work->state = 4;
        break;
    case 4: {
        s32 result;

        func_6A9B10(func_0() + 0x43, NULL);
        if (func_0056D0B0(work) == 0) {
            break;
        }
        result = work->result;
        if (result == 1) {
            work->slot = work->cursor;
            func_0(3);
            SosaGuide_Close();
            MSList_Suspend(1);
            work->state = 5;
        } else if (result == 2) {
            SWEF_FadeOut(0x30, 1, 0);
            work->state = 6;
        } else if (result == 3) {
            func_0056D638(work);
            return 1;
        } else if (result == 5 || result == 6) {
            func_0056D408(work);
            func_0(work->chara);
            return 1;
        } else {
            return 1;
        }
        break;
    }
    case 5:
        if (func_0056D178(work)) {
            s32 result = work->result;
            if (result == 1) {
                work->flags2 |= 4;
                func_0056ED10(work->chara, work->slot, work->cursor);
                func_0(work->chara);
                MSDispWindow_Refresh();
                goto close;
            } else if (result == 2) {
            close:
                func_0();
                func_0(0);
                if (work->flags & 0x2000) {
                    SosaGuide_Open(3);
                }
                MSList_Suspend(0);
                MSList_ButtonMode(2);
                work->state = 4;
            } else {
                return 1;
            }
        }
        break;
    case 6:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        func_0();
        func_0056D3C8(work);
        work->state = 7;
        break;
    case 7:
        if (MSDispWindow_GetStat() != 0) {
            return 1;
        }
        func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
        FMAP_TaskDispOn();
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(1);
        func_0056D478(work);
        MSList_Suspend(1);
        work->state = 8;
        goto msgon;
    case 8:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
    resume:
        MSList_Suspend(0);
        work->state = 0;
        break;
    }
    return 1;
}
