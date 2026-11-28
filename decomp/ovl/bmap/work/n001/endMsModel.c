#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
extern s8 D_00586614;
extern void func_00517538(MsModelSlot *slot);
/* code */
/* Deletes the scenes, cameras and lights of the MS model views and releases every model slot. */
void endMsModel(void)
{
    s16 i;
    s16 j;
    MsModelSlot *slots;

    for (i = 0; i < D_00586614; i++) {
        B3D_DelScene(((B3dCamera *)B3D_GetCamera(i + 0x11))->unk11);
        B3D_DelCamera(i + 0x11);
        for (j = 0; j < 4; j++) {
            B3D_DelLight(i * 4 + 2 + j);
        }
    }
    if (D_00586610 != NULL) {
        slots = (MsModelSlot *)D_00586610->state;
        for (i = 0; i < 3; i++) {
            func_00517538(&slots[i]);
        }
    }
}
