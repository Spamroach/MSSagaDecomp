#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtSceneCockpit { s32 model; u8 pad4[0x1E4]; } EvtSceneCockpit;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[2]; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[0x6C]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
typedef struct CptPairEntry { s32 unk0; s32 unk4; } CptPairEntry;
extern Task *D_0063E248;
extern CptPairEntry D_0063E250[6];
extern EvtSceneCockpit D_0063E280[];
extern s32 D_005967C0[];
extern s32 D_005967E0[8];
extern f32 D_00596900[4];
extern u8 D_00596910[2][4];
extern s32 D_00596BF0;
extern B3dV3d D_00596BF8;
extern B3dV3d D_00596C08;
extern void func_00557670(Task *task);
/* code */
/* Creates the cockpit task: five model slots with their scene space and two lights each, the cockpit cameras and the effect slots. */
void CPT_RgstTask(void)
{
    u8 kinds[2] = { 0, 1 };
    CptWork *work;
    B3dLightSlot *light;
    B3dCameraParam *cam;
    s32 i;
    s32 j;
    s32 lightNo;

    D_0063E248 = SYS_RgstTask(func_00557670, sizeof(CptWork), 0);
    work = (CptWork *)D_0063E248->state;
    D_00596BF0 = 0;
    for (i = 0; i < 5; i++) {
        work->slot[i].state = 0xFF;
        D_0063E280[i].model = -1;
        B3D_MakeSceneSpace(&D_00596BF8, &D_00596C08, i + 8);
        for (j = 0; j < 2; j++) {
            lightNo = i * 2 + 6 + j;
            B3D_MakeLight(kinds[j], lightNo);
            light = B3D_GetLight(lightNo);
            light->unk8 = i + 8;
            light->unk18 = D_00596910[j][0];
            light->unk19 = D_00596910[j][1];
            light->unk1A = D_00596910[j][2];
            light->unk1B = D_00596910[j][3];
            *(s32 *)light->pad10 = 0;
            light->unkC = 0.0f;
            light->unkA = 3;
            if (kinds[j] != 0) {
                B3D_QuatConvertToMatrix((B3dMatrix *)light->unk14, D_00596900[0], D_00596900[1], D_00596900[2], D_00596900[3]);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        work->cameraOwner[i] = 0xFF;
        B3D_CreateCamera(D_005967C0[i]);
        cam = B3D_GetCamera(D_005967C0[i]);
        cam->flags = 0;
        cam->clearColor[0] = 0;
        cam->clearColor[1] = 0;
        cam->clearColor[2] = 0;
        cam->clearColor[3] = 0;
        cam->nearPlane = 0.2f;
        cam->farPlane = 150.0f;
        cam->animHn = -1;
        cam->animParam[0] = 0.0f;
        cam->animParam[1] = 0.0f;
        cam->animParam[2] = 0.0f;
        cam->animParam[3] = 0.0f;
        cam->viewOffset.x = 0.0f;
        cam->viewOffset.y = 0.0f;
        if (D_005967E0[i] != -1) {
            B3D_CreateCamera(D_005967E0[i]);
            cam = B3D_GetCamera(D_005967E0[i]);
            cam->flags = 0;
            cam->clearColor[0] = 0;
            cam->clearColor[1] = 0;
            cam->clearColor[2] = 0;
            cam->clearColor[3] = 0;
            cam->nearPlane = 0.2f;
            cam->farPlane = 150.0f;
            cam->animHn = -1;
            cam->animParam[0] = 0.0f;
            cam->animParam[1] = 0.0f;
            cam->animParam[2] = 0.0f;
            cam->animParam[3] = 0.0f;
            cam->viewOffset.x = 0.0f;
            cam->viewOffset.y = 0.0f;
        }
    }
    for (i = 0; i < 6; i++) {
        D_0063E250[i].unk0 = -1;
        D_0063E250[i].unk4 = 0;
    }
}
