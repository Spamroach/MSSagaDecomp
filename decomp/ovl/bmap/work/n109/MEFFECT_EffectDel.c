#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
extern MeffectSlot D_00654DD8[20];
/* code */
/* Frees an effect slot once its effect has finished (state 0xFF); returns -1 while it still runs. */
s32 MEFFECT_EffectDel(s32 slot)
{
    MeffectSlot *effect;

    effect = &D_00654DD8[slot];
    if (effect->work[0] == 0xFF) {
        effect->id = -1;
        return 1;
    }
    return -1;
}
