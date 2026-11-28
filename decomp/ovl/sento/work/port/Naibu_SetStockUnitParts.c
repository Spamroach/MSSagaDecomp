#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuStockParts { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } NaibuStockParts;
extern char *strcpy(char *dst, const char *src);
typedef struct NaibuStockUnit { u8 name[18]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u16 unk1E; u16 itemNo; u16 parts[5]; u16 weapons[4]; u8 unk34[6]; u8 pad3A[6]; s32 unk40; s32 unk44; } NaibuStockUnit;
typedef struct NaibuStockItem { char name[31]; u8 kind; u16 infoNo; u8 pad22[2]; s32 unk24; } NaibuStockItem;
typedef struct NaibuStockData { u8 pad0[0xBD8]; NaibuStockUnit stock[45]; u8 pad1880[0xA7C]; NaibuStockItem item[1001]; u8 padBF64[0x3744]; NaibuStockParts parts[1]; } NaibuStockData;
#define NAIBU_STOCK ((NaibuStockData *)0x01FDD000)
/* code */
/* Puts a part item on a stock unit: stockNo < 0 takes the first free stock unit and slot 9 re-initialises the given one from a body item (name up to "(", base stats, nothing attached); slots 0-3 (weapons) and 4-8 (parts) attach the item and add its stats. Returns the stock unit number, -1 when the given unit is empty. */
s32 Naibu_SetStockUnitParts(s32 stockNo, s32 slot, s32 itemNo)
{
    NaibuStockParts *parts = &NAIBU_STOCK->parts[NAIBU_STOCK->item[itemNo].infoNo];
    NaibuStockUnit *stock;
    s32 i;
    s32 j;
    u16 empty;

    if (stockNo < 0) {
        /* the original loads this 0xFFFF once in front of the loop, apart from the 0xFFFF of the test */
        for (i = 0, empty = 0xFFFF; i < 45; i++) {
            stock = &NAIBU_STOCK->stock[i];
            if (stock->itemNo == 0xFFFF) {
                strcpy((char *)stock->name, NAIBU_STOCK->item[itemNo].name);
                for (j = 0; stock->name[j] != 0; j++) {
                    if (stock->name[j] == '(') {
                        stock->name[j] = 0;
                        break;
                    }
                }
                stock->unk12 = 0;
                stock->unk13 = 0;
                stock->unk14 = 0;
                stock->unk15 = parts->unk4;
                stock->unk16 = parts->unk2;
                stock->unk18 = parts->unk6;
                stock->unk1A = parts->unk8;
                stock->unk1C = parts->unkA;
                stock->unk1E = parts->unkC;
                stock->itemNo = itemNo;
                stock->parts[0] = empty;
                stock->parts[1] = empty;
                stock->parts[2] = empty;
                stock->parts[3] = empty;
                stock->parts[4] = empty;
                stock->weapons[0] = empty;
                stock->weapons[1] = empty;
                stock->weapons[2] = empty;
                stock->weapons[3] = empty;
                stock->unk34[0] = 0;
                stock->unk34[1] = 0;
                stock->unk34[2] = 0;
                stock->unk34[3] = 0;
                stock->unk34[4] = 0;
                stock->unk34[5] = 0;
                stock->unk40 = parts->unk10;
                stock->unk44 = 0;
                return i;
            }
        }
        for (;;) {
        }
    }
    stock = &NAIBU_STOCK->stock[stockNo];
    if (stock->itemNo == 0xFFFF) {
        return -1;
    }
    switch (slot) {
    case 0:
    case 1:
    case 2:
    case 3:
        stock->weapons[slot] = itemNo;
        break;
    case 4:
        stock->parts[0] = itemNo;
        break;
    case 5:
        stock->parts[1] = itemNo;
        break;
    case 6:
        stock->parts[2] = itemNo;
        break;
    case 7:
        stock->parts[3] = itemNo;
        break;
    case 8:
        stock->parts[4] = itemNo;
        break;
    case 9:
        strcpy((char *)stock->name, NAIBU_STOCK->item[itemNo].name);
        for (j = 0; stock->name[j] != 0; j++) {
            if (stock->name[j] == '(') {
                stock->name[j] = 0;
                break;
            }
        }
        stock->unk12 = 0;
        stock->unk13 = 0;
        stock->unk14 = 0;
        stock->unk15 = parts->unk4;
        stock->unk16 = parts->unk2;
        stock->unk18 = parts->unk6;
        stock->unk1A = parts->unk8;
        stock->unk1C = parts->unkA;
        stock->unk1E = parts->unkC;
        stock->itemNo = itemNo;
        stock->parts[0] = 0xFFFF;
        stock->parts[1] = 0xFFFF;
        stock->parts[2] = 0xFFFF;
        stock->parts[3] = 0xFFFF;
        stock->parts[4] = 0xFFFF;
        stock->weapons[0] = 0xFFFF;
        stock->weapons[1] = 0xFFFF;
        stock->weapons[2] = 0xFFFF;
        stock->weapons[3] = 0xFFFF;
        stock->unk34[0] = 0;
        stock->unk34[1] = 0;
        stock->unk34[2] = 0;
        stock->unk34[3] = 0;
        stock->unk34[4] = 0;
        stock->unk34[5] = 0;
        stock->unk40 = parts->unk10;
        stock->unk44 = 0;
        return stockNo;
    }
    stock->unk15 += parts->unk4;
    stock->unk16 += parts->unk2;
    stock->unk18 += parts->unk6;
    stock->unk1A += parts->unk8;
    stock->unk1C += parts->unkA;
    stock->unk1E += parts->unkC;
    if (parts->unk10 != 0) {
        if (stock->unk40 == 0) {
            stock->unk40 = parts->unk10;
        }
    }
    return stockNo;
}
