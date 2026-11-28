#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
extern void func_00516F50(MsModelSlot *slot);
/* code */
/* Updates all four MS model slots and deletes the model task once every slot is free. */
void func_00517688(void)
{
    MsModelSlot *slots;
    s16 i;

    if (D_00586610 == NULL) {
        return;
    }
    slots = (MsModelSlot *)D_00586610->state;
    for (i = 0; i < 4; i++) {
        func_00516F50(&slots[i]);
    }
    for (i = 0; i < 4; i++) {
        if (slots[i].state != -1) {
            return;
        }
    }
    SYS_DelTask(D_00586610);
    D_00586610 = NULL;
}
