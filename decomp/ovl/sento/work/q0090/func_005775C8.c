#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefModel { u8 state; u8 pad1[1]; u8 nodeNum; u8 flags; u8 callback; u8 pad5[0x1B]; u8 nodeMode[8]; B3dV3d scale; u8 pad34[4]; B3dV3d nodeScale[8]; u8 pad98[0xC8]; s32 handle; s32 txd; s32 anim; } SefModel;
extern void *RwFrameScale(B3dRwFrame *frame, B3dV3d *scale, s32 combineOp);
/* code */
/* Model frame callback: applies the effect model's root and node scales and turns billboard nodes to the camera. */
void func_005775C8(s32 handle)
{
    SefModel *model = D_005F1090;
    B3dRwFrame *frame;
    B3dModel *b3dModel;
    s32 i;

    for (i = 0; i < 100; i++, model++) {
        if (model->handle == handle) {
            break;
        }
    }
    if (i == 100) {
        PS2_SysError3("SEF EFFECT SCALE CB ERROR\n", 0, 0, 0, 0);
    }
    RwFrameScale(B3D_ModelGetFrame(handle, 1), &model->scale, 1);
    for (i = 0; i < model->nodeNum; i++) {
        frame = B3D_ModelGetFrame(handle, i + 2);
        if (frame != NULL && (model->nodeScale[i].x != 1.0f || model->nodeScale[i].y != 1.0f || model->nodeScale[i].z != 1.0f)) {
            RwFrameScale(frame, &model->nodeScale[i], 1);
        }
        if (model->nodeMode[i] == 1) {
            b3dModel = B3D_GetModel(handle);
            B3D_SetMatrixLookAt((B3dMatrix *)b3dModel->matrix,
                                &RwFrameGetLTM((B3dRwFrame *)((B3dCamera *)B3D_GetCamera(3))->camera->parent)->m.pos, NULL);
        }
    }
    RwFrameUpdateObjects(B3D_ModelGetFrame(handle, 1));
}
