#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern B3dV3d D_005A48D8[18];
extern B3dRwFrame *RwFrameScale(B3dRwFrame *frame, const B3dV3d *v, s32 combineOp);
/* code */
/* Scales node 2 of a model by the per-frame scale table (frame number at model+0x5C, first 18 frames only). */
void func_00567020(s32 handle)
{
    u32 frame;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    if (frame < 18) {
        rwFrame = B3D_ModelGetFrame(handle, 2);
        if (rwFrame != NULL) {
            RwFrameScale(rwFrame, &D_005A48D8[frame], 1);
        }
    }
}
