#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapBunkatsu { u8 state; u8 no; s16 mapNo; u8 pad4[0xA]; } FmapBunkatsu;
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
/* code */
/* Resets the 64 map-division (bunkatsu) slots: numbered, idle, no map loaded. */
void func_0052FD90(void)
{
    FmapBunkatsu *slot = FMAP_glb_bunkatsu;
    u32 i;

    for (i = 0; i < 64; i++) {
        slot->no = i;
        slot->state = 0;
        slot->mapNo = -1;
        slot++;
    }
}
