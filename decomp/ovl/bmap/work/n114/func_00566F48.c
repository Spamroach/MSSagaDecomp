#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern B3dV3d *D_005988F0[3];
extern B3dRwFrame *RwFrameScale(B3dRwFrame *frame, const B3dV3d *v, s32 combineOp);
/* code */
/* Scales three nodes of a model by the per-frame scale tables (frame number at model+0x5C, first 60 frames only). */
void func_00566F48(s32 handle)
{
    s32 nodes[3] = { 2, 3, 8 };
    u32 i;
    u32 frame;
    B3dV3d *scales;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    for (i = 0; i < 3; i++) {
        scales = D_005988F0[i];
        rwFrame = B3D_ModelGetFrame(handle, nodes[i]);
        if (rwFrame != NULL && frame < 60) {
            RwFrameScale(rwFrame, &scales[frame], 1);
        }
    }
}
