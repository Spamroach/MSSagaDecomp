#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Normalizes a list of up to 3 ids (0xFFFF ends it): sets each count (5 for ids 0x3B0..0x3D6, which are remapped), merges duplicates and closes the gap. */
void func_006A4A28(u16 *ids, u16 *counts)
{
    s32 n;

    for (n = 0; n < 3 && ids[n] != 0xFFFF; n++) {
        if ((u32)(ids[n] - 0x3B0) < 0x27) {
            ids[n] -= 0x33;
            counts[n] = 5;
        } else {
            counts[n] = 1;
        }
    }
    if (n == 0) {
        return;
    }
    if (n == 2) {
        if (ids[0] == ids[1]) {
            counts[0] += counts[1];
            counts[1] = 0;
            ids[1] = 0xFFFF;
        }
    } else if (n == 3) {
        if (ids[0] == ids[1]) {
            counts[0] += counts[1];
            counts[1] = 0;
            ids[1] = 0xFFFF;
        }
        if (ids[0] == ids[2]) {
            counts[0] += counts[2];
            counts[2] = 0;
            ids[2] = 0xFFFF;
        }
        if (ids[1] == ids[2] && ids[1] != 0xFFFF) {
            counts[1] += counts[2];
            counts[2] = 0;
            ids[2] = 0xFFFF;
        }
    }
    if (ids[1] == 0xFFFF && ids[2] != 0xFFFF) {
        ids[1] = ids[2];
        counts[1] = counts[2];
        ids[2] = 0xFFFF;
        counts[2] = 0;
    }
}
