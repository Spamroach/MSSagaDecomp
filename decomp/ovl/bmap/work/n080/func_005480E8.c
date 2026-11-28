#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00630F60;
/* code */
/* Shows one dungeon map model half transparent on top and hides up to two others. */
void func_005480E8(s32 near, s32 mid, s32 far)
{
    B3dModel *model;

    model = B3D_GetModel(near);
    model->unkE |= 1;
    B3D_ModelSetNodeZMask(near, -1, 3);
    B3D_ModelSetNodeBlend(near, -1, 3);
    B3D_ModelSetMaterialAlpha(0x50, near, -1);
    if (mid != -1) {
        model = B3D_GetModel(mid);
        model->unkE &= ~1;
    }
    if (far != -1) {
        model = B3D_GetModel(far);
        model->unkE &= ~1;
    }
    D_00630F60 = near;
}
