#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
extern MeffectSlot D_00654DD8[20];
extern void func_005674B8(const char *fmt, ...);
/* code */
/* Starts a map effect in a free effect slot and returns the slot (-1 when all slots are busy). */
s32 MEFFECT_EffectStart(s32 effectNo)
{
    s32 i;

    for (i = 19; i >= 0; i--) {
        if (D_00654DD8[i].id == -1) {
            break;
        }
    }
    if (i < 0) {
        func_005674B8("EFFECT RUN NO SPACE \n");
        return -1;
    }
    D_00654DD8[i].id = effectNo;
    D_00654DD8[i].work[0] = 0;
    return i;
}
