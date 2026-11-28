#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Reorders the 6 mobile suit slots: entries still present in the new list keep their order, new ones are appended. */
void WINCMN_SetMSStatus(s8 *slots, s8 *list)
{
    s8 result[6];
    s8 rest[6];
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        result[i] = -1;
        rest[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        if (list[i] == -1) {
            break;
        }
        rest[i] = list[i];
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            if (rest[j] != -1 && rest[j] == slots[i]) {
                result[count++] = slots[i];
                rest[j] = -1;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (rest[i] != -1) {
            result[count++] = rest[i];
        }
    }
    for (i = 0; i < 6; i++) {
        slots[i] = result[i];
    }
}
