#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmaGsysInfo { s16 unk0; s16 items[10]; } MnmaGsysInfo;
extern MnmaGsysInfo MNMA_gsys_info[39];
extern s32 func_694CC8(s32 itemNo);
extern s32 MMSF_ApplyItemCount(u16 itemNo, s32 num);
extern s32 func_694E28(s32 stockNo, s32 slot, s32 itemNo);
/* code */
/* Builds a stock MS from the parts set of a G-system entry; returns 0 if no entry, parts full or no free stock slot. */
s32 MNMF_GSysCreateStockMS(s32 msNo, s32 noBody)
{
    MnmaGsysInfo *info;
    s32 i;
    s32 item;
    s32 stockNo;
    s16 *parts;

    info = MNMA_gsys_info;
    for (i = 0; i < sizeof(MNMA_gsys_info) / sizeof(MNMA_gsys_info[0]); i++, info++) {
        if (info->items[0] == msNo) {
            break;
        }
    }
    if (i == 39) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (info->items[i] >= 0 && func_694CC8((u16)info->items[i]) >= 99) {
            return 0;
        }
    }
    for (i = 0; i < 45; i++) {
        if (GLB_DATA->unkBD8[i].unk20[0] == 0xFFFF) {
            break;
        }
    }
    if (i == 45) {
        return 0;
    }
    item = info->items[0];
    if (item >= 0) {
        if (!noBody) {
            MMSF_ApplyItemCount(item, 1);
        }
        stockNo = func_694E28(-1, 9, item);
    }
    item = info->items[1];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 4, item);
    }
    item = info->items[2];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 5, item);
    }
    item = info->items[3];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 6, item);
    }
    item = info->items[4];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 7, item);
    }
    item = info->items[5];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 8, item);
    }
    parts = &info->items[6];
    for (i = 0; i < 4; i++, parts++) {
        item = *parts;
        if (item >= 0) {
            MMSF_ApplyItemCount(item, 1);
            func_694E28(stockNo, i, item);
        }
    }
    return 1;
}
