#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[2]; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[0x6C]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
extern Task *D_0063E248;
extern s32 D_005967C0[];
extern s16 D_00596820[];
/* code */
/* Stores the camera parameters of cockpit slot `no` and applies them to every camera the slot owns, widening the view window for camera kinds 1..12 and 13..21. */
void CPT_SetCameraParam(s32 no, s32 param0, s32 param1)
{
    CptWork *work;
    B3dCameraParam *cam;
    s32 i;

    f32 width = 76608.0f;
    f32 height = 74240.0f;
    f32 inverseWidth = (1.0f / 512.0f);

    work = (CptWork *)D_0063E248->state;
    work->slot[no].camParam0 = param0;
    work->slot[no].camParam1 = param1;
    for (i = 0; i < 8; i++) {
        if (no != work->cameraOwner[i]) {
            continue;
        }
        func_00558DB0(D_005967C0[i], work->slot[no].model, param0, param1);
        if (work->slot[no].cameraKind >= 1 && work->slot[no].cameraKind <= 12) {
            cam = B3D_GetCamera(D_005967C0[i]);
            cam->viewWindow.x = cam->viewWindow.x * D_00596820[work->slot[no].cameraKind] * inverseWidth;
        }
        if (work->slot[no].cameraKind >= 13 && work->slot[no].cameraKind <= 21) {
            cam = B3D_GetCamera(D_005967C0[i]);
            cam->viewWindow.x = cam->viewWindow.x * width / height;
        }
    }
}
