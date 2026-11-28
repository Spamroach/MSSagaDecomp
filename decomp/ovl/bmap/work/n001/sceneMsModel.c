#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
/* code */
/* Moves a slot's MS model to the scene of the given camera. */
s32 sceneMsModel(s16 id, s16 camera)
{
    MsModelSlot *slots;
    B3dCamera *cam;
    s32 ret;

    if (D_00586610 != NULL) {
        slots = (MsModelSlot *)D_00586610->state;
        cam = (B3dCamera *)B3D_GetCamera(camera);
        slots += id;
        slots->scene = cam->unk11;
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}
