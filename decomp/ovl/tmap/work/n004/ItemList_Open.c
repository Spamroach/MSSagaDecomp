#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; u16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
typedef struct ItemListStockItem { u8 pad0[4]; s32 unk4; u8 pad8[0x20]; } ItemListStockItem;
typedef struct ItemListGlbData { s32 credit; u8 pad4[0x7AE]; s8 itemNum[983]; u8 padB89[0x4F]; LdmsMsModel ms[45]; u8 pad1880[0xA9C]; ItemListStockItem item[983]; } ItemListGlbData;
#define ITEMLIST_STOCK_MS ((LdmsMsModel *)0x01FDDBD8)
#define ITEMLIST_GLB ((ItemListGlbData *)0x01FDD000)
extern Task *func_6A0CA8(s32 priority);
extern void func_0056DED0(Task *task);
extern s32 func_0056F188(s32 itemIdx);
extern s32 func_0056F3C8(u8 kind, u16 infoNo);
extern s32 TownNaibu_GetBuyPrice(s16 itemNo, s16 shopNo);
extern s32 TownNaibu_GetSellPrice(s16 itemNo, s16 shopNo);
extern s32 TownNaibu_GetStockUnitSellPrice(u8 stockIdx);
extern s32 sobiChuItemCnt(s32 itemNo);
extern Task *D_00591C30;
extern Task *D_00591C34;
extern Task *D_00591C38;
extern Task *D_00591C3C;
extern Task *D_00591C40;
extern s32 D_00591C44;
extern s32 D_00591C48;
extern s32 D_00591C4C;
extern s32 D_00591C50;
extern u16 D_0064FB00[];
extern s32 D_00650308[];
extern s8 D_00651318[];
extern s8 D_00651720[0x404];
extern f32 D_00651B24;
extern s32 D_00651B28;
extern s32 D_00651B30;
extern s32 D_00651B38;
extern s32 D_00651B3C;
extern s32 D_00651B40;
extern s32 D_00651B44;
extern s32 D_00651B50;
extern s32 D_00651B54;
extern s32 D_00651B60;
extern s8 D_00651B8E;
extern u16 glb_shopItemList[][12];
extern s32 win_texHIdxList[];
/* code */
/* Opens the shop's item list (buy list of a shop, or the sell list of stock units and items) with its windows. */
s32 ItemList_Open(s32 sell, s32 withInfo, s32 shopNo, s32 camera)
{
    TmapWinWork *win;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 id;
    u16 itemNo;
    s32 price;
    s32 y;

    D_00651B44 = sell;
    D_00651B54 = withInfo;
    D_00651B50 = shopNo;
    D_00651B28 = 1;
    D_00591C44 = 4;
    D_00651B38 = 0;
    D_00651B30 = 0;
    D_00591C30 = SYS_RgstTask(func_0056DED0, 0, (u16)D_00591C50);
    if (D_00591C30 == NULL) {
        return -1;
    }
    for (i = 0; (u32)i < sizeof(D_00651720); i++) {
        D_00651720[i] = -1;
    }
    D_00651B3C = 0;
    D_00651B40 = 0;
    if (D_00651B44 != 0) {
        for (i = 0; i < 45; i++) {
            if (ITEMLIST_STOCK_MS[i].parts[0] != 0xFFFF) {
                D_0064FB00[D_00651B40] = func_0056F3C8(2, ITEMLIST_STOCK_MS[i].parts[0]);
                D_00651720[D_00651B40] = i;
                if (ITEMLIST_STOCK_MS[i].parts[0] == 0x11 || ITEMLIST_STOCK_MS[i].parts[0] == 4) {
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
            if (ITEMLIST_GLB->itemNum[i] != 0) {
                if (ITEMLIST_GLB->itemNum[i] - sobiChuItemCnt(i) > 0) {
                    D_0064FB00[D_00651B40] = i;
                    if (ITEMLIST_GLB->item[i].unk4 == -1 || ITEMLIST_GLB->credit > 999998) {
                        D_00650308[D_00651B40] = -1;
                        D_00651318[D_00651B40] = 1;
                    } else {
                        D_00650308[D_00651B40] = TownNaibu_GetSellPrice(i, D_00651B50);
                        D_00651318[D_00651B40] = 0;
                    }
                    D_00651B40++;
                }
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            itemNo = glb_shopItemList[D_00651B50][i];
            if (itemNo != 0xFFFF) {
                D_0064FB00[D_00651B40] = itemNo;
                price = TownNaibu_GetBuyPrice(itemNo, D_00651B50);
                D_00650308[D_00651B40] = price;
                if (ITEMLIST_GLB->credit < price || ITEMLIST_GLB->itemNum[itemNo] >= 99) {
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
    }
    D_00651B3C = (D_00651B40 >= 9) ? 8 : D_00651B40;
    D_00591C34 = func_6A0CA8(D_00591C50 - 1);
    if (D_00591C34 == NULL) {
        SYS_DelTask(D_00591C30);
        return -1;
    }
    win = (TmapWinWork *)D_00591C34->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 8;
    win->unkA = D_00651B3C * 0x18 + 0x40;
    win->unk33 = 1;
    win->unk6 = 0x38;
    win->unk8 = 0x132;
    if (D_00651B3C > 0) {
        win->unkC = 1;
        win->unkE = 4;
        win->unk10 = D_00651B30 * 0x18 + 0x28;
        win->unk12 = 0xC0;
        win->unk14 = 0x16;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk32 = 1;
    if (D_00651B40 >= 9) {
        win->unk17 = 1;
        win->unk20 = 0x1F;
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_00651B3C - 1) * 0x18;
        D_00651B24 = (f32)win->unk22 / (f32)D_00651B40;
        win->unk18 = D_00651B24 * (f32)D_00651B3C - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_00591C4C;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_00591C48 + 0xC;
    for (i = 0; i < 8; i++) {
        prim = B3D_Get2DDrawPrim(D_00591C48 + i);
        prim->unkF = 3;
        prim->unkC = camera;
        prim->unkD = 1;
        prim->unk8 = 0x100;
        prim->unkE = D_00591C4C + 4;
        prim->color.r = 0xFF;
        prim->color.g = 0xFF;
        prim->color.b = 0xFF;
        prim->color.a = 0xFF;
        prim->unk28 = -1;
        prim->unk2A = 0;
        prim->unk2C = 0;
        prim->unk2E = 0x14;
        prim->unk30 = 0x14;
        prim->unk32 = 0;
        prim->unk34 = 0;
        prim->unk38 = 1.0f;
        prim->unk3C = 0;
        prim->x = win->unk4 + 7;
        y = win->unk6 + 0x28;
        prim->y = i * 0x18 + y;
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_00591C48 + i);
    }
    for (i = 0; i < 4; i++) {
        id = i + 8;
        prim = B3D_Get2DDrawPrim(D_00591C48 + id);
        prim->unk8 = (i & 1) ? 0x120 : 0x100;
        prim->unkC = camera;
        prim->unkF = 3;
        prim->unkD = 3;
        prim->color.r = 0xFF;
        prim->color.g = 0xFF;
        prim->color.b = 0xFF;
        prim->color.a = 0xFF;
        prim->unk28 = win_texHList[win_texHIdxList[0x52]];
        prim->unk2E = 0x10;
        prim->unk2A = 0;
        if (i >= 2) {
            prim->unk2C = 0x11;
            prim->unk30 = 7;
            prim->unkE = D_00591C4C + 4;
        } else {
            prim->unk2C = 0x19;
            prim->unk30 = 6;
            prim->unkE = D_00591C4C + 5;
        }
        prim->unk32 = 0;
        prim->unk38 = 1.0f;
        prim->unk34 = 0;
        prim->unk3C = 0;
        prim->x = win->unk4 + 0xFD;
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_00591C48 + id);
    }
    D_00591C38 = func_6A0CA8(D_00591C50 - 1);
    win = (TmapWinWork *)D_00591C38->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk32 = 0;
    win->unk33 = 0;
    win->unk17 = 0;
    win->unkC = 0;
    win->unk4 = 0x138;
    win->unk6 = 0x59;
    win->unk8 = 0xC0;
    win->unkA = 0x1E;
    win->unk24 = D_00591C4C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_00591C48 + 0x18;
    D_00591C3C = func_6A0CA8(D_00591C50 - 1);
    win = (TmapWinWork *)D_00591C3C->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk32 = 0;
    win->unk33 = 0;
    win->unk17 = 0;
    win->unkC = 0;
    win->unk4 = 0x138;
    win->unk6 = 0x7B;
    win->unk8 = 0xC0;
    win->unkA = 0x1E;
    win->unk24 = D_00591C4C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_00591C48 + 0x1D;
    if (D_00651B54 != 0) {
        D_00591C40 = func_6A0CA8(D_00591C50 - 1);
        win = (TmapWinWork *)D_00591C40->state;
        win->unk0 = 0;
        win->unk1 = 100;
        win->unk2 = 100;
        win->unk32 = 0;
        win->unk33 = 0;
        win->unk17 = 0;
        win->unkC = 0;
        win->unk4 = 0x138;
        win->unk6 = 0x9D;
        win->unk8 = 0xC0;
        win->unkA = 0x9B;
        win->unk24 = D_00591C4C;
        win->unk28 = 1;
        win->unk2C = camera;
        win->unk30 = D_00591C48 + 0x22;
        func_0056F188(D_0064FB00[0]);
        win->unk3 = D_00651B8E != -1;
    }
    if (D_00651720[0] == -1) {
        D_00651B60 = 1;
    } else {
        D_00651B60 = ITEMLIST_GLB->itemNum[D_0064FB00[0]];
    }
    return 0;
}
