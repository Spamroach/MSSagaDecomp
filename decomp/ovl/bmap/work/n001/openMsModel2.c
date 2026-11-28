#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
extern Task *D_00586610;
extern void func_00517688(void);
extern void FMAP_DISC_ReadCancel(s16 readId, s16 fileId);
/* code */
/* Reserves an MS model slot (id -1 = first free one from the top) and starts loading it into a scene. */
s32 openMsModel2(s16 id, s16 msNo, s16 scene, s16 flags)
{
    MsModelSlot *slots;
    MsModelSlot *slot;
    s16 i;

    if (id == -1) {
        for (id = 3; id >= 0; id--) {
            if (slots[id].state == -1) {
                break;
            }
        }
        if (id < 0) {
            return -1;
        }
    }
    if (D_00586610 == NULL) {
        D_00586610 = SYS_RgstTask((void (*)(Task *))func_00517688, 0xC0, 0x18);
        if (D_00586610 == NULL) {
            return -1;
        }
        slots = (MsModelSlot *)D_00586610->state;
        for (i = 0; i < 4; i++) {
            slots[i].state = -1;
            slots[i].model = -1;
            slots[i].msNo = slots[i].model;
            slots[i].shownMsNo = -1;
            slots[i].scene = -1;
            slots[i].anim = -1;
            slots[i].readId = -1;
            slots[i].animFile = -1;
            slots[i].flags = 7;
        }
    } else {
        slots = (MsModelSlot *)D_00586610->state;
    }
    slot = &slots[id];
    if (slot->readId != -1) {
        switch (DISC_ReadEndChk(slot->readId)) {
        case 0:
            FMAP_DISC_ReadCancel(slot->readId, slot->animFile);
            break;
        case 1:
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->animFile)));
            break;
        }
    }
    slot->flags = flags;
    slot->model = id + 1;
    slot->msNo = msNo;
    slot->scene = scene;
    slot->animFile = slot->readId = slot->anim = -1;
    slot->state = 0;
    return id;
}
