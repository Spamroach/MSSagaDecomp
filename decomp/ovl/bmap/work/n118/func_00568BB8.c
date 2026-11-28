#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
typedef struct BmapShopMsgTbl { s16 *msg; s32 unk4; } BmapShopMsgTbl;
extern BmapShopMsgTbl D_00598FA8[];
extern void MSList_Close(void);
extern s32 MSList_Suspend(s32 suspend);
extern s32 MSList_ButtonMode(s32 mode);
extern void MSList_Refresh(void);
extern void FMAP_TaskDispOff(void);
extern void FMAP_TaskDispOn(void);
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern void ShopMenu_Disp(s32 on);
extern s32 ShopMenu_Refresh(void);
extern void SosaGuide_Open(s32 mode);
extern void SosaGuide_Close(void);
extern void TMENU_StatusWinOpen(s32 chara);
extern void TMENU_StatusWinClose(void);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgOff(s32 id);
extern void ESEF_LFilterSetDispChunk(s32 chunk);
extern s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg);
extern s32 Kakunin2_Close(void);
extern void func_6AB2B0(s32 unit, s32 x, s32 y);
extern void func_6AB368(s32 chara);
extern void func_6AB3B0(void);
extern void func_6ACFE0(s32 chara, s32 x, s32 y, u8 mode);
extern void func_6AD0E0(s32 chara);
extern void func_6AD110(void);
extern void func_6AD128(void);
extern void func_00569140(BmapPartsShopWork *work, s32 arg1, s32 itemNo);
extern s32 func_0056CAF8(BmapPartsShopWork *work);
extern s32 func_0056CBE8(BmapPartsShopWork *work);
extern void func_0056CE88(BmapPartsShopWork *work);
extern s32 func_0056CF08(BmapPartsShopWork *work);
extern void func_0056D370(BmapPartsShopWork *work, s32 on);
extern void func_0056D3C8(BmapPartsShopWork *work);
extern void func_0056D408(BmapPartsShopWork *work);
extern void func_0056D478(BmapPartsShopWork *work);
extern void func_0056D4A8(BmapPartsShopWork *work);
extern void func_0056D5A8(BmapPartsShopWork *work, s32 on);
extern void func_0056D638(BmapPartsShopWork *work);
extern s32 func_0056D898(void);
extern s32 func_0056DC30(s32 unk8, s32 chara, s32 itemNo);
extern void func_0056DD80(s32 unk8, s32 chara, s32 itemNo);
/* code */
/* Parts shop main step: unit list, status window, parts list and the buy/equip confirmation. */
s32 func_00568BB8(BmapPartsShopWork *work)
{
    s32 sel;
    s32 msgOfs;
    s32 result;

    switch (work->state) {
    case 0:
        if (func_0056CBE8(work)) {
            if (work->result == 1) {
                work->chara = work->cursor;
                SWEF_FadeOut(0x30, 1, 0);
                work->state = 2;
            } else if (work->result == 2) {
                MSList_Close();
                work->unk0 = 2;
                work->state = 0;
                return 1;
            } else if (work->result == 3) {
                work->chara = work->cursor;
                TMENU_StatusWinOpen(work->chara);
                work->state = 1;
            list_off:
                func_0056D4A8(work);
                ShopMenu_Disp(0);
                MSF_MsgOff(work->msgId);
            }
        }
        break;
    case 1:
        func_0056CE88(work);
        if (work->result == 2) {
            TMENU_StatusWinClose();
            work->state = 0;
            func_0056D478(work);
        list_on:
            ShopMenu_Disp(1);
            ShopMenu_Refresh();
            msgOfs = (work->flags2 & 1) ? 3 : 2;
            MSF_MsgOn(work->msgId, work->msgBase + msgOfs);
        }
        break;
    case 2:
        if (SWEF_FadeSync() == 0) {
            FMAP_TaskDispOff();
            func_0(work->chara, work->unk8, 3);
            func_6AB2B0(work->chara, 8, 0x38);
            func_6ACFE0(work->chara, 8, 0x10A, 1);
            func_00569140(work, 0, -1);
            func_0(1);
            func_0056D370(work, 1);
            if (!(work->flags & 0x4000)) {
                func_0056D5A8(work, 1);
            }
            SWEF_FadeIn(0x30, 1, 0);
            ESEF_LFilterSetDispChunk(0);
            func_6A9B10(0x52, NULL);
            work->state = 3;
            goto list_off;
        }
        break;
    case 3:
        if (SWEF_FadeSync() == 0) {
            func_0(0);
            work->state = 4;
        }
        break;
    case 4:
        sel = func_0();
        func_6A9B10(sel + 0x52, NULL);
        func_00569140(work, sel, -1);
        if (func_0056CF08(work)) {
            result = work->result;
            if (result == 1) {
                work->unk1A = work->cursor;
                Kakunin2_Open(1, 0x158, 0x82, 3);
                func_0(1, 3);
                func_0(1, func_0056DC30(work->unk8, work->chara, work->unk1A));
                if (!(work->flags & 0x4000)) {
                    func_0056D5A8(work, 1);
                }
                SosaGuide_Close();
                MSList_Suspend(1);
                work->state = 5;
            } else if (result == 2) {
                SWEF_FadeOut(0x30, 1, 0);
                work->state = 6;
            } else if (result == 3) {
                func_0056D5A8(work, !(work->flags & 0x4000));
                func_0056D638(work);
            } else if (result == 5 || result == 6) {
                func_0056D408(work);
                func_0(work->chara);
                func_6AB368(work->chara);
                func_6AD0E0(work->chara);
                func_00569140(work, sel, -1);
            }
        }
        break;
    case 5:
        if (func_0056CAF8(work)) {
            result = work->result;
            if (result == 1) {
                work->flags2 |= 1;
                func_0056DD80(work->unk8, work->chara, work->unk1A);
                func_0(work->chara);
                MSList_Refresh();
                func_00569140(work, work->unk1A, -1);
                func_0(0, func_0056D898());
                func_0(1, func_0056DC30(work->unk8, work->chara, work->unk1A));
            } else if (result != 2) {
                break;
            }
            Kakunin2_Close();
            func_0(1);
            if (work->flags & 0x2000) {
                SosaGuide_Open(3);
            } else if (work->flags & 0x4000) {
                func_0056D5A8(work, 0);
            }
            func_0(0);
            func_6AD110();
            MSList_Suspend(0);
            MSList_ButtonMode(2);
            work->state = 4;
        }
        break;
    case 6:
        if (SWEF_FadeSync() == 0) {
            func_0();
            func_6AB3B0();
            func_6AD128();
            func_0056D3C8(work);
            if (work->flags & 0x4000) {
                func_0056D5A8(work, 0);
            }
            work->state = 7;
        }
        break;
    case 7:
        if (MSDispWindow_GetStat() == 0) {
            func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
            FMAP_TaskDispOn();
            SWEF_FadeIn(0x30, 1, 0);
            ESEF_LFilterSetDispChunk(1);
            func_0056D478(work);
            MSList_Suspend(1);
            work->state = 8;
            goto list_on;
        }
        break;
    case 8:
        if (SWEF_FadeSync() == 0) {
            MSList_Suspend(0);
            work->state = 0;
        }
        break;
    }
    return 1;
}
