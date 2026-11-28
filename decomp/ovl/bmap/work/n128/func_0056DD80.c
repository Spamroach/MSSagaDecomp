#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 TownNaibu_MsKyokaCostLevel(s16 no, s32 unused, s32 *cost);
extern s32 TownNaibu_HpKaizo(s16 no, s8 stock);
extern void TownNaibu_KogekiKaizo(s16 no, s8 stock, s32 *out);
extern s32 TownNaibu_UndoKaizo(s16 no, s8 stock);
extern u8 func_0056D8B0(s32 unitNo, s32 slot);
/* code */
/* Buys one upgrade of `kind` (0 HP, 1 attack, 2 mobility) for a unit (no >= 0) or stocked MS (~no); returns whether a further upgrade is still possible. */
s32 func_0056DD80(s32 shop, s32 no, s32 kind)
{
    s32 cost[4];
    s32 attack[2];
    s32 msNo;
    s32 total;
    s32 limit;
    s32 level;
    s32 i;

    msNo = no;
    if (msNo < 0) {
        msNo = -msNo - 1;
    }
    total = 0;
    limit = TownNaibu_MsKyokaCostLevel(no, (s8)shop, cost);
    for (i = 0; i < 3; i++) {
        level = func_0056D8B0(no, i);
        if (i == kind && level >= 8) {
            return 0;
        }
        total += level;
        if (total >= limit) {
            return 0;
        }
    }
    if (GLB_DATA->unk0 < cost[kind]) {
        return 0;
    }
    GLB_DATA->unk0 -= cost[kind];
    if (kind == 0) {
        TownNaibu_HpKaizo(msNo, (u32)no >> 31);
    } else if (kind == 1) {
        TownNaibu_KogekiKaizo(msNo, (u32)no >> 31, attack);
    } else if (kind == 2) {
        TownNaibu_UndoKaizo(msNo, (u32)no >> 31);
    }
    level = func_0056D8B0(no, kind);
    if (level >= 8) {
        return 0;
    }
    total++;
    return total < limit;
}
