#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinInfo { s32 result; s32 itemNo; s32 locked; } GmenuWinInfo;
typedef struct BmapEcapShopWork { s16 done; s16 state; s16 kind; u8 pad6[2]; u16 itemNo; u16 flags; GmenuWinInfo info; u8 pad18[0x14]; s32 msgId; s32 msgBase; s32 unk34; } BmapEcapShopWork;
typedef struct MnmaGsysInfo { s16 unk0; s16 items[10]; } MnmaGsysInfo;
extern MnmaGsysInfo MNMA_gsys_info[39];
typedef struct BmapKaizoStep { u8 count; u8 hp; u8 attack; u8 move; } BmapKaizoStep;
extern BmapKaizoStep D_00598F48[5];
extern s32 MMSF_ApplyItemCount(u16 itemNo, s32 num);
extern s32 func_694E28(s32 stockNo, s32 slot, s32 itemNo);
extern s32 TownNaibu_HpKaizo(s16 no, s8 stock);
extern s32 TownNaibu_UndoKaizo(s16 no, s8 stock);
extern void TownNaibu_KogekiKaizo(s16 no, s8 stock, s32 *out);
/* code */
/* Builds the G-system MS for the chosen item as a stock MS, upgrades it by the amount of that item held
 * and returns how many of the item that used (50 when fewer than the first step are held). */
s32 func_0056FE50(BmapEcapShopWork *work)
{
    s32 out[2];
    MnmaGsysInfo *info;
    BmapKaizoStep *step;
    s16 *parts;
    s32 i;
    s32 n;
    s32 held;
    s32 item;
    s32 stockNo;
    s32 count;

    info = MNMA_gsys_info;
    for (i = 0; i < sizeof(MNMA_gsys_info) / sizeof(MNMA_gsys_info[0]); i++, info++) {
        if (info->unk0 == work->itemNo) {
            item = info->items[0];
            if (item >= 0) {
                MMSF_ApplyItemCount(item, 1);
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
            for (n = 0; n < 4; n++, parts++) {
                item = *parts;
                if (item >= 0) {
                    MMSF_ApplyItemCount(item, 1);
                    func_694E28(stockNo, n, item);
                }
            }
            held = (s8)GLB_DATA->unk7B2[work->itemNo];
            step = &D_00598F48[4];
            for (n = 0; n < sizeof(D_00598F48) / sizeof(D_00598F48[0]); n++, step--) {
                if (held >= step->count) {
                    for (count = 0; count < step->hp; count++) {
                        TownNaibu_HpKaizo(stockNo, 1);
                    }
                    for (count = 0; count < step->attack; count++) {
                        TownNaibu_KogekiKaizo(stockNo, 1, out);
                    }
                    for (count = 0; count < step->move; count++) {
                        TownNaibu_UndoKaizo(stockNo, 1);
                    }
                    break;
                }
            }
            work->unk34 = stockNo;
            if (n == 5) {
                return 50;
            }
            return step->count;
        }
    }
    return 0;
}
