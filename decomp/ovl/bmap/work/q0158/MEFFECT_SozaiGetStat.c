#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
extern MeffectSozai D_006562C0[0x1B2];
extern s32 D_005A3670[][5];
extern const s32 D_005A2A58[][6];
/* code */
/* Returns 1 when every material of a set (set -1: of all sets) has finished loading, else 0. */
s32 MEFFECT_SozaiGetStat(s32 set)
{
    u32 i;
    u32 j;
    u32 k;
    s32 no;
    s32 part;
    s32 n;

    if (set != -1) {
        for (i = 0; i < 5; i++) {
            part = D_005A3670[set][i];
            if (part == -1) {
                continue;
            }
            for (j = 0; j < 6; j++) {
                /* the material number lives in the counter the all-sets branch uses for its inner loop */
                k = D_005A2A58[part][j];
                if ((s32)k == -1) {
                    continue;
                }
                if (D_006562C0[k].stat != 5) {
                    return 0;
                }
            }
        }
        return 1;
    }
    for (n = 0; D_005A3670[n][0] != -1; n++) {
        for (j = 0; j < 5; j++) {
            part = D_005A3670[n][j];
            if (part == -1) {
                continue;
            }
            for (k = 0; k < 6; k++) {
                no = D_005A2A58[part][k];
                if (no == -1) {
                    continue;
                }
                if (D_006562C0[no].stat == 1 || D_006562C0[no].stat == 2) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
