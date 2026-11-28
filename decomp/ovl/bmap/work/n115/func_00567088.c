#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern B3dRwFrame *RwFrameScale(B3dRwFrame *frame, const B3dV3d *v, s32 combineOp);
/* code */
/* Pulses two nodes of a model over a 60-frame cycle (scale 1.0 -> 1.05/1.2 -> 1.0, frame number at model+0x5C). */
void func_00567088(s32 handle)
{
    s32 nodes[2] = { 2, 3 };
    s32 frame;
    B3dV3d scale;
    B3dRwFrame *rwFrame;
    s32 i;

    frame = *(s32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    if (frame < 30) {
        scale.x = scale.y = ((f32)frame * 5.0f / 30.0f + 100.0f) / 100.0f;
        scale.z = ((f32)frame * 20.0f / 30.0f + 100.0f) / 100.0f;
    } else {
        scale.x = scale.y = ((f32)(frame - 30) * -5.0f / 30.0f + 105.0f) / 100.0f;
        scale.z = ((f32)(frame - 30) * -20.0f / 30.0f + 120.0f) / 100.0f;
    }
    for (i = 0; i < 2; i++) {
        rwFrame = B3D_ModelGetFrame(handle, nodes[i]);
        if (rwFrame != NULL) {
            RwFrameScale(rwFrame, &scale, 1);
        }
    }
}
