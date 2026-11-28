#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Insertion sort of an s8 key array (ascending if order == 1, else descending), moving the s8 values along. */
void BLGF_InsSortS8(s8 *keys, s8 *values, s8 count, s32 order)
{
    s8 i;
    s8 j;
    s8 key;
    s8 value;

    if (order == 1) {
        for (i = 1; i < count; i++) {
            key = keys[i];
            value = values[i];
            for (j = i - 1; j >= 0 && keys[j] >= key; j--) {
                keys[j + 1] = keys[j];
                values[j + 1] = values[j];
            }
            keys[j + 1] = key;
            values[j + 1] = value;
        }
    } else {
        for (i = 1; i < count; i++) {
            key = keys[i];
            value = values[i];
            for (j = i - 1; j >= 0 && keys[j] <= key; j--) {
                keys[j + 1] = keys[j];
                values[j + 1] = values[j];
            }
            keys[j + 1] = key;
            values[j + 1] = value;
        }
    }
}
