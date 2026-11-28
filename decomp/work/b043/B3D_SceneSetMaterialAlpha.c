#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Sets the alpha of every material of the given scene (RpWorld) through a material callback. */
s32 B3D_SceneSetMaterialAlpha(u8 alpha, s32 handle, s32 mode)
{
    B3dMaterialAlphaArg arg;
    B3dSceneSlot *slot;

    if (handle < 0 || handle > D_004430F4) {
        func_00121FE8("B3D_SceneSetMaterialAlpha::modelHandle Error %d\n", handle);
        return -1;
    }
    slot = &D_004430C0[handle];
    if (slot->unk0 == NULL) {
        func_00121FE8("B3D_SceneSetMaterialAlpha::clump == NULL Error %d\n", handle);
        return -1;
    }
    arg.material = mode;
    arg.alpha = alpha;
    RpWorldForAllMaterials(slot->unk0, func_00120400, &arg);
    return 1;
}
