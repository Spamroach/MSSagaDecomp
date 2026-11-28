#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgReviseFlag { s16 used; u16 waza; u16 group[4]; } BlgReviseFlag;
extern BlgReviseFlag D_0058FDF0[7];
/* code */
/* Revise logic: checks whether charge wazaNo may be used this turn (none of its group is used yet) and marks it
 * used; the entry of charge `slot` (the previous choice, -1 for none) is released first and re-marked on failure. */
s32 func_0052D560(s32 wazaNo, s32 slot)
{
    BlgReviseFlag *prev = NULL;
    u32 i;
    s32 j;
    u32 k;
    u32 n;
    u16 group;

    if (slot >= 0) {
        for (k = 0; k < 7; k++) {
            if (D_0058FDF0[k].waza == slot) {
                D_0058FDF0[k].used = 0;
                prev = &D_0058FDF0[k];
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (D_0058FDF0[i].waza == wazaNo) {
            if (D_0058FDF0[i].used == 0) {
                for (j = 0; j < 4; j++) {
                    group = D_0058FDF0[i].group[j];
                    if (group == 0xFFFF) {
                        break;
                    }
                    for (n = 0; n < 7; n++) {
                        if (D_0058FDF0[n].waza == group && D_0058FDF0[n].used != 0) {
                            if (prev != NULL) {
                                prev->used = 1;
                            }
                            return 0;
                        }
                    }
                }
                D_0058FDF0[i].used = 1;
                return 1;
            }
            if (prev != NULL) {
                prev->used = 1;
            }
            return 0;
        }
    }
    return 1;
}
