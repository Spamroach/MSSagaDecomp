#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
extern MeffectSozai D_006562C0[0x1B2];
extern s32 D_005A3670[][5];
extern s32 D_005A2A58[][6];
/* code */
/* Requests the effect materials of a material set: each one is marked for loading or gets one more reference. */
s32 MEFFECT_SozaiRegist(s32 set)
{
    u32 i;
    u32 j;
    s32 part;
    s32 no;
    MeffectSozai *sozai;

    for (i = 0; i < 5; i++) {
        part = D_005A3670[set][i];
        if (part == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            no = D_005A2A58[part][j];
            if (no == -1) {
                continue;
            }
            sozai = &D_006562C0[no];
            if (sozai->stat == 0) {
                sozai->refCount = 1;
                sozai->stat = 1;
            } else if (sozai->stat == 1) {
                sozai->refCount++;
            } else if (sozai->stat == 2) {
                sozai->refCount++;
            } else if (sozai->stat == 3) {
                sozai->refCount = 1;
                sozai->stat = 2;
            } else if (sozai->stat == 4) {
                sozai->refCount = 1;
                sozai->stat = 1;
            } else if (sozai->stat == 5) {
                sozai->refCount++;
            }
        }
    }
    return 1;
}
