#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
typedef struct B3dAnimModel { u8 pad0[0xE]; s16 unkE; u8 pad10[4]; B3dRwMatrix *matrix; u8 pad18[0x10]; s16 anim; s16 nextAnim; f32 animTime; f32 animDuration; s32 animBlend; f32 animSpeed; u8 pad3C[0x40]; } B3dAnimModel;
extern void FMAP_DISC_ReadCancel(s16 readId, s16 fileId);
extern void FMAP_B3D_DelAnimation(s32 handle);
extern void FMAP_LDMS_RemoveModel(u8 no);
/* code */
/* Releases one MS model slot: cancels a pending animation read, frees the animation and removes the model. */
void func_00517538(MsModelSlot *slot)
{
    B3dAnimModel *model;

    if (slot->state == -1) {
        return;
    }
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
    slot->readId = -1;
    slot->animFile = -1;
    model = (B3dAnimModel *)B3D_GetModel(slot->model);
    model->unkE = 0;
    if (slot->anim != -1) {
        model->anim = -1;
        model->nextAnim = -1;
        model->animTime = 0.0f;
        model->animDuration = 0.0f;
        model->animBlend = 0;
        model->animSpeed = 0.0f;
        FMAP_B3D_DelAnimation(slot->anim);
        slot->anim = -1;
    }
    switch (LDMS_GetMSStat(slot->model)) {
    case 1:
        slot->state = 0x28;
        break;
    case 0:
        slot->state = -1;
        break;
    case 2:
    case 3:
        slot->shownMsNo = -1;
        FMAP_LDMS_RemoveModel(slot->model);
        slot->state = -1;
        break;
    }
}
