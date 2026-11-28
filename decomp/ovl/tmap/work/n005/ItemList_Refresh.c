#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct GlbStockUnit { char name[18]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u16 unk1E; u16 itemNo; u16 unk22[8]; u16 unk32; u8 unk34[6]; u8 pad3A[6]; s32 unk40; s32 unk44; } GlbStockUnit;
typedef struct GlbStockItem { char name[31]; u8 kind; u16 infoNo; u8 pad22[2]; s32 unk24; } GlbStockItem;
typedef struct GlbStockParts { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbStockParts;
typedef struct GlbStockData { u8 pad0[0xBD8]; GlbStockUnit stock[45]; u8 pad1880[0xA7C]; GlbStockItem item[1001]; u8 padBF64[0x3744]; GlbStockParts parts[1]; } GlbStockData;
#define GLB_STOCK ((GlbStockData *)0x01FDD000)
typedef struct GlbItemBox { s32 unk0; u16 id[983]; s8 count[983]; } GlbItemBox;
#define GLB_ITEM_BOX ((GlbItemBox *)0x01FDD000)
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; u16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
extern Task *D_00591C34;
extern u16 D_0064FB00[];
extern s32 D_00650308[];
extern s8 D_00651318[];
extern s8 D_00651720[0x404];
extern f32 D_00651B24;
extern s32 D_00651B30;
extern s32 D_00651B38;
extern s32 D_00651B3C;
extern s32 D_00651B40;
extern s32 D_00651B44;
extern s32 D_00651B50;
extern s32 D_00651B60;
extern u16 glb_shopItemList[][12];
extern s32 func_0056F3C8(u8 kind, u16 infoNo);
extern s32 sobiChuItemCnt(s32 itemNo);
extern s32 TownNaibu_GetSellPrice(s16 itemNo, s16 shopNo);
extern s32 TownNaibu_GetStockUnitSellPrice(u8 stockIdx);
extern s32 TownNaibu_GetBuyPrice(s16 itemNo, s16 shopNo);
/* code */
/* Rebuilds the shop's item list (sell: stock units and owned items, buy: the shop's goods) with prices and fixes up the scroll bar and cursor. */
s32 ItemList_Refresh(void)
{
    s32 i;
    u16 itemNo;
    GlbStockUnit *stock;
    TmapWinWork *work;

    for (i = 0; i < sizeof(D_00651720); i++) {
        D_00651720[i] = -1;
    }
    D_00651B3C = 0;
    D_00651B40 = 0;
    if (D_00651B44 != 0) {
        for (i = 0; i < 45; i++) {
            stock = &GLB_STOCK->stock[i];
            if (stock->itemNo != 0xFFFF) {
                D_0064FB00[D_00651B40] = func_0056F3C8(2, stock->itemNo);
                D_00651720[D_00651B40] = i;
                if (stock->itemNo == 0x11 || stock->itemNo == 4) {
                    D_00650308[D_00651B40] = -1;
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00650308[D_00651B40] = TownNaibu_GetStockUnitSellPrice(i);
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
        for (i = 0; i < 983; i++) {
            if (GLB_ITEM_BOX->count[i] != 0 && GLB_ITEM_BOX->count[i] - sobiChuItemCnt(i) > 0) {
                D_0064FB00[D_00651B40] = i;
                if (GLB_STOCK->item[i].unk24 == -1 || GLB_ITEM_BOX->unk0 > 999998) {
                    D_00650308[D_00651B40] = -1;
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00650308[D_00651B40] = TownNaibu_GetSellPrice(i, D_00651B50);
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            itemNo = glb_shopItemList[D_00651B50][i];
            if (itemNo != 0xFFFF) {
                D_0064FB00[D_00651B40] = itemNo;
                D_00650308[D_00651B40] = TownNaibu_GetBuyPrice(itemNo, D_00651B50);
                if (GLB_ITEM_BOX->unk0 < D_00650308[D_00651B40] || GLB_ITEM_BOX->count[itemNo] >= 99) {
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
    }
    work = (TmapWinWork *)D_00591C34->state;
    D_00651B3C = (D_00651B40 > 8) ? 8 : D_00651B40;
    work->unkA = D_00651B3C * 24 + 0x40;
    if (D_00651B40 > 8) {
        work->unk17 = 1;
        work->unk20 = 0x1F;
        work->unk22 = work->unk14 + (D_00651B3C - 1) * 24;
        D_00651B24 = (f32)work->unk22 / (f32)D_00651B40;
        work->unk18 = D_00651B24 * (f32)D_00651B3C - 8.0f;
        if (work->unk18 < 2.0f) {
            work->unk18 = 2.0f;
        }
        if (D_00651B40 < D_00651B38 + D_00651B3C) {
            D_00651B38 = D_00651B40 - D_00651B3C;
        }
    } else {
        D_00651B38 = 0;
        work->unk17 = 0;
    }
    if (D_00651B3C > 0) {
        if (D_00651B30 >= D_00651B3C) {
            D_00651B30 = D_00651B3C - 1;
        }
    } else {
        work->unkC = 0;
    }
    i = D_0064FB00[D_00651B38 + D_00651B30];
    if (D_00651720[D_00651B38 + D_00651B30] == -1) {
        D_00651B60 = 1;
    } else {
        D_00651B60 = GLB_ITEM_BOX->count[i];
    }
    return D_00651B40;
}
