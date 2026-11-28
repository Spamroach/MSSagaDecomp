#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0058F328[][36];
/* code */
/* Returns the dungeon floor whose model list contains map id, or -1. */
s16 func_005473E0(s16 mapId)
{
    s32 floor;
    s32 i;

    for (floor = 0; floor < 47; floor++) {
        for (i = 0; i < 36; i++) {
            if (D_0058F328[floor][i] == mapId) {
                return floor;
            }
        }
    }
    return -1;
}
