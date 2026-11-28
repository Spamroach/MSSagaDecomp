#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
extern MeffectSlot D_00654DD8[20];
extern MeffectSozai D_006562C0[0x1B2];
/* code */
/* Returns bit 0 when an effect still runs and bit 1 when a material is still loaded or loading. */
s32 MEFFECT_GetStat(void)
{
    s32 stat;
    s32 i;

    stat = 0;
    for (i = 19; i >= 0; i--) {
        if (D_00654DD8[i].id != -1) {
            stat |= 1;
        }
    }
    for (i = 0x1B1; i >= 0; i--) {
        if (D_006562C0[i].stat != 0) {
            stat |= 2;
        }
    }
    return stat;
}
