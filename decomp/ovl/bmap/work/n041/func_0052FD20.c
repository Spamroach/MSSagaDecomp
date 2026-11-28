#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapBunkatsu { s8 state; s8 group; s16 fileNo; s16 unk4; s8 readId; s8 msSlot; s16 msNo; s16 model; s16 index; } FmapBunkatsu;
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
extern s8 D_00587F2E;
/* code */
/* Returns 1 when no split load is busy (every slot idle, loaded or finished). */
s32 func_0052FD20(void)
{
    u32 i;

    if (D_00587F2E) {
        return 0;
    }
    for (i = 0; i < 64; i++) {
        switch (FMAP_glb_bunkatsu[i].state) {
        case 0:
        case 4:
        case 8:
            break;
        default:
            return 0;
        }
    }
    return 1;
}
