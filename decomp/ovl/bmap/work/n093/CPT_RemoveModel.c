#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtSceneCockpit { s32 model; u8 pad4[0x1E4]; } EvtSceneCockpit;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[2]; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[0x6C]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern EvtSceneCockpit D_0063E280[];
extern void FMAP_setSceneModel(s16 id, s16 disp);
/* code */
/* Frees cockpit slot `no`: releases its cameras and hides its two models. */
void CPT_RemoveModel(s32 no)
{
    CptWork *work;
    s32 i;

    work = (CptWork *)D_0063E248->state;
    work->slot[no].state = 0xFF;
    D_0063E280[no].model = -1;
    for (i = 0; i < 8; i++) {
        if (no == work->cameraOwner[i]) {
            work->cameraOwner[i] = 0xFF;
        }
    }
    FMAP_setSceneModel(work->slot[no].model, -1);
    FMAP_setSceneModel(work->slot[no].subModel, -1);
}
