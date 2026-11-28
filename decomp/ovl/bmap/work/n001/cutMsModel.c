#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
extern void FMAP_B3D_DelAnimation(s32 handle);
/* code */
/* Stops the animation of a slot's MS model and marks the slot idle; returns the model handle. */
s32 cutMsModel(s16 id)
{
    MsModelSlot *slot;
    B3dModelParam *model;

    if (D_00586610 == NULL) {
        return -1;
    }
    slot = &((MsModelSlot *)D_00586610->state)[id];
    model = (B3dModelParam *)B3D_GetModel(slot->model);
    model->flags &= ~2;
    model->animHn[0] = -1;
    model->animHn[1] = -1;
    model->animParam[0] = 0.0f;
    model->animParam[1] = 0.0f;
    model->animParam[2] = 0.0f;
    model->animParam[3] = 0.0f;
    if (slot->anim != -1) {
        FMAP_B3D_DelAnimation(slot->anim);
        slot->anim = -1;
    }
    slot->state = -1;
    return slot->model;
}
