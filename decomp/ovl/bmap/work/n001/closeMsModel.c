#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
extern void func_00517538(MsModelSlot *slot);
/* code */
/* Releases the MS model of a slot; returns the slot or -1 when the task is not running. */
s32 closeMsModel(s16 id)
{
    s32 ret;

    if (D_00586610 != NULL) {
        func_00517538(&((MsModelSlot *)D_00586610->state)[id]);
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}
