#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapCustomMs { u8 used; u8 pad1[0x1F]; s16 msNo; s16 model; u8 pad24[0x2C]; s16 anim; u8 pad52[2]; s16 nextAnim; u8 pad56[6]; f32 animTime; u8 pad60[4]; f32 nextAnimTime; u8 pad68[4]; f32 animSpeed; f32 animScale; u8 pad74[0x10]; } FmapCustomMs;
extern FmapCustomMs FMAP_glb_customMsModel[6];
extern s8 FMAP_glb_customMsReload[6];
extern Task *FMAP_glb_task_info;
typedef struct FmapWorldSelect { s32 index; } FmapWorldSelect;
extern void FMAP_LDMS_SetModel(u8 no, u16 modelId, u8 mode, u8 flags);
extern void FMAP_LDMS_RemoveModel(u8 no);
/* code */
/* Reloads the model of every custom MS slot: frees the old one, sets the new MS model and restarts its animation. */
void FMAP_MsReload(void)
{
    FmapTaskWork *work;
    FmapCustomMs *slot;
    B3dModelParam *model;
    u16 msNo;
    s16 modelId;
    s32 flags;
    s16 i;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        for (i = 0; i < 6; i++) {
            slot = &FMAP_glb_customMsModel[i];
            if (slot->used == 0 || slot->msNo == -1) {
                continue;
            }
            switch (LDMS_GetMSStat(slot->model)) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                FMAP_LDMS_RemoveModel(slot->model);
                break;
            }
            msNo = slot->msNo;
            if ((u16)(msNo - 0x44C) < 6) {
                flags = 7;
                modelId = msNo - 0x44C;
            } else if ((u16)(msNo - 0x446) < 6) {
                flags = 0x17;
                modelId = msNo - 0x446;
            } else if (msNo >= 0x401 && msNo < 0x40C) {
                flags = 7;
                modelId = msNo - 0x3FB;
            } else if (msNo >= 0x40C && msNo < 0x417) {
                flags = 0x27;
                modelId = msNo - 0x406;
            } else if (msNo >= 0x41A && msNo < 0x447) {
                flags = 7;
                modelId = msNo - 0x400;
            } else if ((u16)(msNo - 0x2EE) < 0x10F) {
                flags = 7;
                modelId = msNo - 0x2A7;
            }
            FMAP_LDMS_SetModel(slot->model, modelId, 1, flags);
            model = (B3dModelParam *)B3D_GetModel(slot->model);
            model->flags |= 3;
            /* D_0058DB40 is read as a struct member: the load stays behind the flags store, as in the original. */
            model->world = work->unk58[((FmapWorldSelect *)&D_0058DB40)->index];
            if (slot->anim != -1 && slot->nextAnim != -1) {
                model->flags |= 2;
                model->animHn[0] = slot->anim & 0x7FFF;
                model->animHn[1] = slot->nextAnim & 0x7FFF;
                model->animParam[0] = slot->animTime;
                model->animParam[1] = slot->nextAnimTime;
                model->animParam[2] = slot->animScale / slot->animSpeed;
                model->animParam[3] = 1.0f;
            } else if (slot->anim != -1) {
                model->flags |= 2;
                model->animHn[0] = slot->anim & 0x7FFF;
                model->animHn[1] = -1;
                model->animParam[0] = 0.0f;
                model->animParam[1] = B3D_GetAnimationDuration(model->animHn[0]);
                model->animParam[2] = slot->animTime;
                model->animParam[3] = 1.0f;
            } else if (slot->nextAnim != -1) {
                model->flags |= 2;
                model->animHn[0] = slot->nextAnim & 0x7FFF;
                model->animHn[1] = -1;
                model->animParam[0] = 0.0f;
                model->animParam[1] = B3D_GetAnimationDuration(model->animHn[0]);
                model->animParam[2] = slot->nextAnimTime;
                model->animParam[3] = 1.0f;
            } else {
                model->animHn[1] = model->animHn[0] = -1;
            }
            FMAP_glb_customMsReload[i] = 1;
        }
    }
}
