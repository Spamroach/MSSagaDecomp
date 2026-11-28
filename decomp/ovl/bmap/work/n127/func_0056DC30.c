#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 TownNaibu_MsKyokaCostLevel(s16 no, s32 unused, s32 *cost);
/* code */
/* Returns entry `index` of the MS upgrade cost table computed for unit `no` (shop number passed as s8). */
s32 func_0056DC30(s32 shopNo, s32 no, s32 index)
{
    s32 cost[4];

    TownNaibu_MsKyokaCostLevel((s16)no, (s8)shopNo, cost);
    return cost[index];
}
