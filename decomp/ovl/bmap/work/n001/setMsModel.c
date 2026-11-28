#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
/* code */
/* Sets the position and/or rotation of a slot's MS model. */
s32 setMsModel(s16 id, B3dV3d *pos, B3dV3d *rot)
{
    MsModelSlot *slots;

    if (D_00586610 == NULL) {
        return -1;
    }
    slots = (MsModelSlot *)D_00586610->state;
    if (pos != NULL) {
        slots[id].pos = *pos;
    }
    if (rot != NULL) {
        slots[id].rot = *rot;
    }
    return id;
}
