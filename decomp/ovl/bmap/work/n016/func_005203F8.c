#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapCustomMs { u8 used; u8 pad1[0x1F]; s16 msNo; s16 model; u8 pad24[0x2C]; s16 anim; u8 pad52[2]; s16 nextAnim; u8 pad56[6]; f32 animTime; u8 pad60[4]; f32 nextAnimTime; u8 pad68[4]; f32 animSpeed; f32 animScale; u8 pad74[0x10]; } FmapCustomMs;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapCustomMs FMAP_glb_customMsModel[6];
extern s8 FMAP_glb_customMsReload[6];
extern s8 FMAP_glb_customMsEye[6];
extern Task *FMAP_glb_task_info;
extern void FMAP_LDMS_LightModelDisp(s16 no, s16 msNo, s16 disp, s16 mode);
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
extern void func_0052AE28(s16 id, s16 msNo);
/* code */
/* Waits for the reloaded custom MS models; shows each one once it is loaded (stops at the first one still loading). */
void func_005203F8(void)
{
    FmapTaskWork *work;
    FmapCustomMs *slot;
    B3dModelParam *model;
    s32 idx;
    s16 i;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    for (i = 0; i < 6; i++) {
        if (FMAP_glb_customMsReload[i] == 0) {
            continue;
        }
        slot = &FMAP_glb_customMsModel[i];
        if (slot->used == 0 || slot->msNo == -1) {
            continue;
        }
        switch (LDMS_GetMSStat(slot->model)) {
        case 1:
            return;
        case 0:
        case 2:
            FMAP_glb_customMsReload[i] = 0;
            break;
        case 3:
            model = (B3dModelParam *)B3D_GetModel(slot->model);
            FMAP_LDMS_LightModelDisp(slot->model, slot->msNo, model->world, FMAP_glb_customMsEye[i] == 1 ? 2 : 1);
            LDMS_SceneSetModel(slot->model, model->world);
            if ((u16)slot->msNo >= 0x446 && (u16)slot->msNo < 0x44C) {
                idx = slot->msNo - 0x446;
                if (work->unk10C[idx] != GLB_DATA->unkB89[idx]
                    && func_0052A270(FMAP_maddress(work->unk68)->unk88, -1, slot->msNo, -1, -1) != 0) {
                    func_0052AE28(slot->msNo + 0x2C84, slot->msNo);
                }
            }
            FMAP_glb_customMsReload[i] = 0;
            break;
        }
    }
}
