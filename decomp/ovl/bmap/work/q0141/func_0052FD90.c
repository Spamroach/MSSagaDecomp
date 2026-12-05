#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
/* code */
/* Resets the 64 map-division (bunkatsu) slots: numbered, idle, no map loaded. */
void func_0052FD90(void)
{
    FmapBunkatsu *slot = FMAP_glb_bunkatsu;
    u32 i;

    for (i = 0; i < 64; i++) {
        slot->group = i;
        slot->state = 0;
        slot->fileNo = -1;
        slot++;
    }
}
