#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 MMSF_ApplyItemCount(u16 itemNo, s32 count);
extern s32 MNMF_GSysCreateStockMS(s32 msNo, s32 count);
extern s32 func_694E28(s32 stockNo, s32 slot, s32 itemNo);
/* code */
/* Gives the contents of an item box (item, MS or money); returns the message for a failure, or -1. */
s32 func_00554C08(s32 kind, s32 *itemNo, s32 *count)
{
    s32 msg;
    s32 money;
    GlbItemRow *row;

    msg = -1;
    switch (kind) {
    case 0 ... 4:
        *count = MMSF_ApplyItemCount(*itemNo, *count);
        if (*count < 0) {
            msg = 0x1276;
        } else if (kind == 2) {
            row = GLB_ITEM_ROW(*itemNo);
            if (GLB_ITEM_KIND(row) == kind && GLB_DATA->unkF6A8[GLB_ITEM_INFONO(row)].unk0 == 0) {
                func_694E28(-1, 9, *itemNo);
            }
        } else if (kind == 4) {
            if (MNMF_GSysCreateStockMS(*itemNo, 1) == 0) {
                msg = 0x1276;
            }
        }
        break;
    case 5:
        if (GLB_DATA->unk0 > 999998 && *itemNo > 0) {
            msg = 0x129C;
        } else {
            money = *itemNo;
            if (GLB_DATA->unk0 + money > 999999) {
                money = 999999 - GLB_DATA->unk0;
            } else if (GLB_DATA->unk0 + money < 0) {
                money = -GLB_DATA->unk0;
            }
            GLB_DATA->unk0 += money;
            *itemNo = money;
        }
        break;
    }
    return msg;
}
