#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct GlbStockUnit { char name[18]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u16 unk1E; u16 itemNo; u16 unk22[8]; u16 unk32; u8 unk34[6]; u8 pad3A[6]; s32 unk40; s32 unk44; } GlbStockUnit;
typedef struct GlbStockItem { char name[31]; u8 kind; u16 infoNo; u8 pad22[2]; s32 unk24; } GlbStockItem;
typedef struct GlbStockParts { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbStockParts;
typedef struct GlbStockData { u8 pad0[0xBD8]; GlbStockUnit stock[45]; u8 pad1880[0xA7C]; GlbStockItem item[1001]; u8 padBF64[0x3744]; GlbStockParts parts[1]; } GlbStockData;
#define GLB_STOCK ((GlbStockData *)0x01FDD000)
/* code */
/* Puts a unit body item (kind 2, parts type 0) into the first free stock unit slot, named after the item up to "本体". */
void func_0051B730(u16 itemNo)
{
    GlbStockUnit *stock;
    s32 found;
    s32 i;

    if (GLB_STOCK->item[itemNo].kind != 2) {
        return;
    }
    if (GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk0 != 0) {
        return;
    }
    found = -1;
    for (i = 0; i < 45; i++) {
        if (GLB_STOCK->stock[i].itemNo == 0xFFFF) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        PS2_SysError2("STOCK_UNIT AKI NASHI");
    }
    stock = &GLB_STOCK->stock[i];
    for (i = 0; i < 18; i++) {
        if (strncmp(&GLB_STOCK->item[itemNo].name[i], "\x96\x7B\x91\xCC", 4) == 0) {
            stock->name[i] = 0;
            break;
        }
        stock->name[i] = GLB_STOCK->item[itemNo].name[i];
    }
    stock->unk12 = 0;
    stock->unk13 = 0;
    stock->unk14 = 0;
    stock->unk15 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk4;
    stock->unk16 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk2;
    stock->unk18 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk6;
    stock->unk1A = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk8;
    stock->unk1C = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unkA;
    stock->unk1E = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unkC;
    stock->itemNo = itemNo;
    stock->unk22[0] = 0xFFFF;
    stock->unk22[1] = 0xFFFF;
    stock->unk22[2] = 0xFFFF;
    stock->unk22[3] = 0xFFFF;
    stock->unk22[4] = 0xFFFF;
    stock->unk22[5] = 0xFFFF;
    stock->unk22[6] = 0xFFFF;
    stock->unk22[7] = 0xFFFF;
    stock->unk32 = 0xFFFF;
    stock->unk34[0] = 0;
    stock->unk34[1] = 0;
    stock->unk34[2] = 0;
    stock->unk34[3] = 0;
    stock->unk34[4] = 0;
    stock->unk34[5] = 0;
    stock->unk40 = GLB_STOCK->parts[GLB_STOCK->item[itemNo].infoNo].unk10;
    stock->unk44 = 0;
}
