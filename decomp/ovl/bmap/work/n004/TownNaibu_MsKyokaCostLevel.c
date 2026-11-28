#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Fills cost[3] with the upgrade prices of a unit (no >= 0) or stocked MS (~no) from its three upgrade levels. */
s32 TownNaibu_MsKyokaCostLevel(s16 no, s32 unused, s32 *cost)
{
    u8 *level;
    s32 price;
    s32 i;

    if (no >= 0) {
        level = &GLB_DATA->unk1DA8[no].unk12;
        price = GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk24;
    } else {
        /* stock MS ~no: price first, then its level bytes (&unkBD8[-no - 1].unk12) */
        price = GLB_DATA->unk22FC[GLB_DATA->unkBD8[~no].unk20[0]].unk24;
        level = &GLB_DATA->unkBD8[-1].unk12 + -sizeof(GlbRecBD8) * no;
    }
    for (i = 0; i < 3; i++) {
        switch (level[i]) {
        case 0:
            cost[i] = price / 20;
            break;
        case 1:
            cost[i] = price * 3 / 40;
            break;
        case 2:
            cost[i] = price / 10;
            break;
        case 3:
            cost[i] = price * 3 / 20;
            break;
        case 4:
            cost[i] = price / 5;
            break;
        case 5:
            cost[i] = price / 4;
            break;
        case 6:
            cost[i] = price * 6 / 20;
            break;
        case 7:
            cost[i] = price * 8 / 20;
            break;
        default:
            cost[i] = -1;
            break;
        }
    }
    return 24;
}
