#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[2]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgSetFlag(s32 id, u32 flag, s32 arg2);
extern s32 MSF_MsgGetStatus(s32 id);
extern s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg);
extern s32 Kakunin2_Close(void);
extern s32 TownNaibu_GetSellPrice(s16 itemNo, s16 shopNo);
extern s32 TownNaibu_GetStockUnitSellPrice(u8 stockNo);
extern void TownNaibu_SellItem(s16 itemNo, s8 num, s32 price);
extern void TownNaibu_SellStokcUnit(u8 stockNo);
extern s32 TownNaibu_TopMenuSelectChk(s8 kind, s8 shopNo, u8 *exist, u8 *enable);
extern s32 ShopMenu_Disp(s32 disp);
extern s32 ShopMenu_Refresh(void);
extern s32 func_0056C968(s32 arg0);
extern s32 func_0056CAF8(MnmfMapMenuWork *work);
extern s32 func_0056D1F8(MnmfMapMenuWork *work);
extern s32 func_0056D2F8(MnmfMapMenuWork *work);
extern s32 func_0056D898(void);
extern s32 D_00598920[];
/* code */
/* Shop sell mode: pick an item (or a stocked unit), pick the amount, confirm and sell it. */
s32 func_0056ABE0(MnmfMapMenuWork *work)
{
    s32 stock;
    s32 price;
    s32 msg;
    u8 exist;
    u8 enable;

    switch (work->step) {
    case 0:
        func_6A9B10(func_0056C968(func_0()), NULL);
        if (func_0056D1F8(work)) {
            if (work->unk20 == 1) {
                work->unk12 = work->unk24;
                MSF_MsgOn(work->unk44, work->unk48 + 7);
                work->step = 1;
            } else if (work->unk20 == 2) {
                func_0();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 8;
                return 0;
            }
        }
        break;
    case 1:
        if (func_0056D2F8(work)) {
            if (work->unk20 == 1) {
                work->unk1C = work->unk24;
                Kakunin2_Open(0, 0x186, 0x110, 3);
                stock = func_0();
                if (stock >= 0) {
                    D_00598920[0] = TownNaibu_GetStockUnitSellPrice(stock);
                } else {
                    price = TownNaibu_GetSellPrice(work->unk12, work->unk8) * work->unk1C;
                    D_00598920[0] = price;
                }
                MSF_MsgOn(work->unk44, work->unk48 + 9);
                work->step = 2;
            } else if (work->unk20 == 2) {
                goto back;
            }
        }
        break;
    case 2:
        if (func_0056CAF8((BmapPartsShopWork *)work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                work->unk42 |= 2;
                stock = func_0();
                if (stock >= 0) {
                    TownNaibu_SellStokcUnit(stock);
                } else {
                    TownNaibu_SellItem(work->unk12, work->unk1C, D_00598920[0]);
                }
                work->unk56 = 2;
                work->unk58 = 0x102;
                func_0();
                func_0(0, func_0056D898());
                MSF_MsgOn(work->unk44, work->unk48 + 10);
                MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
                work->step = 3;
            } else if (work->unk20 == 2) {
                func_0(0);
                MSF_MsgOn(work->unk44, work->unk48 + 7);
                work->step = 1;
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
            TownNaibu_TopMenuSelectChk(work->menu == 2 ? 1 : 2, work->unk8, &exist, &enable);
            if (enable & 2) {
                func_0();
            back:
                func_0(0);
                msg = (work->unk42 & 2) ? 5 : 4;
                MSF_MsgOn(work->unk44, work->unk48 + msg);
                work->step = 0;
            } else {
                func_0();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 8;
                return 0;
            }
        }
        break;
    }
    return 1;
}
