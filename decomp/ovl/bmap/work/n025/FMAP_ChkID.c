#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the field map area group of a map id (-1 when the id is in no known range). */
s32 FMAP_ChkID(s16 id)
{
    if (id >= 1200 && id < 1239) {
        return 12;
    }
    if (id >= 740 && id < 742) {
        return 10;
    }
    if (id >= 314 && id < 744) {
        return 4;
    }
    if (id >= 1 && id < 750) {
        return 0;
    }
    if (id >= 1107 && id < 1180) {
        return 8;
    }
    if (id >= 750 && id < 1106) {
        return 1;
    }
    if (id >= 1300 && id < 1983) {
        return 5;
    }
    if (id >= 2000 && id < 2690) {
        return 3;
    }
    if (id >= 2800 && id < 3346) {
        return 2;
    }
    if (id >= 4753 && id < 4793) {
        return 6;
    }
    if (id >= 2700 && id < 2778) {
        return 9;
    }
    if (id >= 5000 && id < 11049) {
        return 7;
    }
    if (id >= 4793 && id < 4797) {
        return 11;
    }
    if (id >= 1250 && id < 1261) {
        return 13;
    }
    return -1;
}
