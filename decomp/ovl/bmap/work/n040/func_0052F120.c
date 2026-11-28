#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapBunkatsu { s8 state; s8 group; s16 fileNo; s16 unk4; s8 readId; s8 msSlot; s16 msNo; s16 model; s16 index; } FmapBunkatsu;
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
/* code */
/* Finds the first run of `num` free split-model slots (from slot 6 on); returns its first slot or -1. */
s16 func_0052F120(s16 num)
{
    s16 i;
    s16 j;

    for (i = 6; i < 64; i++) {
        if (FMAP_glb_bunkatsu[i].state == 0) {
            for (j = 1; j < num; j++) {
                if (i + j >= 64 || FMAP_glb_bunkatsu[i + j].state != 0) {
                    break;
                }
            }
            if (j >= num) {
                return i;
            }
        }
    }
    return -1;
}
