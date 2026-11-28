#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Counts the occupied front-row (zenei) party slots. */
s32 WINCMN_GetZeneiNum(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        u8 *slot = (u8 *)0x01FDDB89 + i;

        if (*slot != 0xFF) {
            count++;
        }
    }
    return count;
}
