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
extern void func_0056D370(BmapPartsShopWork *work, s32 on);
extern void func_0056D3C8(BmapPartsShopWork *work);
extern void func_0056D408(BmapPartsShopWork *work);
extern void func_0056D478(BmapPartsShopWork *work);
extern void func_0056D4A8(BmapPartsShopWork *work);
extern void func_0056D638(BmapPartsShopWork *work);
extern s32 func_0056DEE8(s32 chara, s32 slot, s32 itemNo, u16 *buf);
extern s32 func_0056E1C8(BmapPartsShopWork *work, s32 chara, s32 slot, s32 itemNo, u16 *buf, s32 arg5, s32 arg6, s32 arg7);
extern void func_0056E680(BmapPartsShopWork *work);
/* code */
/* Parts shop state machine: pick a unit, open its parts list, try on and buy parts. */
s32 func_00569278(BmapPartsShopWork *work)
{
    BmapMsgParam param;
    u16 buf[16];
    register u16 *items __asm__("$18");
    register s16 error __asm__("$16");
    s32 itemNo;
    s32 msg;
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
                    func_6BDB50(0x25, &param);
                    work->state = 12;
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
    case 12:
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
            ofs = (work->flags2 & 2) ? 5 : 4;
            MSF_MsgOn(work->msgId, work->msgBase + ofs);
        }
        return 1;
    case 2:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        FMAP_TaskDispOff();
        if (work->unk4 == 2) {
            FMAP_TaskSleepOn();
            FMAP_MsFree();
            work->msFreed = 1;
        }
        func_6AE808(work->chara, 8, 0x38, 1);
        func_6ACFE0(work->chara, 8, 0x12B, 1);
        func_00569140(work, -1, -1);
        func_0056D370(work, 1);
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(0);
        func_6A9B10(0x3C, NULL);
        work->state = 3;
        goto msgoff;
    case 3:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        work->state = 4;
        break;
    case 4: {
        s32 result;

        func_6AE930(&work->result);
        msg = work->cursor - 3;
        if (msg < 0) {
            msg = 0;
        }
        func_6A9B10(msg + 0x3C, NULL);
        func_00569140(work, -1, -1);
        func_0056CFD0(work);
        result = work->result;
        if (result == 1) {
            work->slot = work->cursor;
            PartsList_Open(work->slot, work->chara, 3);
            SosaGuide_Close();
            MSList_Suspend(1);
            work->state = 5;
        } else if (result == 2) {
            SWEF_FadeOut(0x30, 1, 0);
            work->state = 7;
        } else if (result == 3) {
            func_0056D638(work);
            return 1;
        } else if (result == 5 || result == 6) {
            func_0056D408(work);
            func_6AE8D8(work->chara);
            func_6AD0E0(work->chara);
            func_00569140(work, -1, -1);
            return 1;
        } else if (result == 10) {
            func_6BE020(0x24, NULL);
            SosaGuide_Close();
            MSList_Suspend(1);
            func_6AEB50();
            func_6AD0F8();
            work->state = 11;
        } else {
            return 1;
        }
        break;
    }
    case 5:
        itemNo = PartsList_GetSelectItem();
        func_6A9B10(func_0056C968(itemNo), NULL);
        func_00569140(work, -1, itemNo);
        if (func_0056D030(work)) {
            s32 result = work->result;
            if (result == 1) {
                if (work->cursor < 0) {
                    goto close;
                }
                {
                    register u16 *arg __asm__("$7");
                    s32 character;
                    register s32 item __asm__("$2");
                    arg = buf;
                    __asm__ ("" : "+r"(arg));
                    character = work->chara;
                    item = (u16)work->cursor;
                    __asm__ ("" : "+r"(item));
                    items = arg;
                    __asm__ ("" : : "r"(items) : "memory");
                    work->itemNo = item;
                    __asm__ volatile ("" :  : "r"(arg));
                    error = func_0056DEE8(character, work->slot, (u16)item, arg);
                }
                work->errMsg = error;
                work->flags &= ~1;
                if (work->errMsg == -1) {
                    work->flags2 |= 2;
                    work->errMsg = func_0056E1C8(work, work->chara, work->slot, work->itemNo, items, 1, 0, 0);
                    if (work->errMsg == -1) {
                        goto refresh;
                    }
                    work->flags |= 1;
                }
                PartsList_SetBright(50);
                func_6BDB50(work->errMsg, (BmapMsgParam *)items);
                work->state = 6;
            } else if (result == 2) {
            close:
                PartsList_Close();
            back:
                func_6AEB68();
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
        func_6BDBF8(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        PartsList_SetBright(100);
        func_6BDBD8();
        if (work->flags & 1) {
            func_0056E1C8(work, work->chara, work->slot, work->itemNo, NULL, 1, 1, 0);
        refresh:
            MSDispWindow_Refresh();
            func_00569140(work, -1, -1);
            goto close;
        }
        PartsInfoPanel_Suspend(0);
        work->state = 5;
        break;
    case 7:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        func_6AEB98();
        func_6AD128();
        func_0056D3C8(work);
        work->state = 8;
        break;
    case 8:
        if (MSDispWindow_GetStat() != 0) {
            return 1;
        }
        if (work->msFreed) {
            FMAP_TaskSleepOff();
            FMAP_MsReload();
        }
        work->state = 9;
        break;
    case 9:
        if (work->msFreed != 0 && FMAP_chkMsReloadIsEnd() == 0) {
            return 1;
        }
        work->msFreed = 0;
        func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
        FMAP_TaskDispOn();
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(1);
        func_0056D478(work);
        MSList_Suspend(1);
        work->state = 10;
        goto msgon;
    case 10:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
    resume:
        MSList_Suspend(0);
        work->state = 0;
        break;
    case 11:
        func_6BE0F0(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        func_6BE0D0();
        func_6AD110();
        if (work->result == 1) {
            work->unk56 = 6;
            work->unk58 = 0x100;
            func_0056E680(work);
            func_00569140(work, -1, -1);
        }
        goto back;
    }
    return 1;
}
