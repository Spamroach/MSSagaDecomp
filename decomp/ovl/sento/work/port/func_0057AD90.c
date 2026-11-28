#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Insertion-sorts the ids by ascending key (both arrays in place) and copies the sorted ids to out. */
void func_0057AD90(s32 *ids, s32 *keys, s32 *out, s32 count)
{
    s32 tmp[2];
    s32 i;
    s32 j;

    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && keys[j - 1] > keys[j]; j--) {
            tmp[0] = ids[j];
            tmp[1] = keys[j];
            ids[j] = ids[j - 1];
            keys[j] = keys[j - 1];
            ids[j - 1] = tmp[0];
            keys[j - 1] = tmp[1];
        }
    }
    for (i = 0; i < count; i++) {
        out[i] = ids[i];
    }
}
