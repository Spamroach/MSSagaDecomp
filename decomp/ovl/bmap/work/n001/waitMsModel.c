#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
/* code */
/* Returns 1 when the MS model of a slot has finished loading (state 0x1E or 0x1F). */
s32 waitMsModel(s16 id)
{
    MsModelSlot *slot;

    if (D_00586610 == NULL) {
        return 0;
    }
    slot = &((MsModelSlot *)D_00586610->state)[id];
    if (slot->state == 0x1E) {
        return 1;
    }
    return slot->state == 0x1F;
}
