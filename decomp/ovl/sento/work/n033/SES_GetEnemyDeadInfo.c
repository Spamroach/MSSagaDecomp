#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005E1C78[];
/* code */
/* Fills out[0..4] with 1 for each enemy (slots 6-10) whose alive flag is clear, else 0. */
void SES_GetEnemyDeadInfo(u8 *out)
{
    s32 i;

    for (i = 6; i < 11; i++) {
        if (D_005E1C78[i] & 1) {
            *out = 0;
        } else {
            *out = 1;
        }
        out++;
    }
}
