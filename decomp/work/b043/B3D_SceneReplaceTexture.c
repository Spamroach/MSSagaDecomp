#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RwTexDictionarySetCurrent(void *dict);
/* code */
/* Makes the given texture dictionary current (none for a negative handle) and re-binds the textures of every material of the scene. */
s32 B3D_SceneReplaceTexture(s32 param, s32 texDic, s32 handle)
{
    s32 data;
    B3dSceneSlot *slot;

    data = param;
    if (handle < 0 || handle > D_004430F4) {
        func_00121FE8("B3D_SceneReplaceTexture::modelHandle Error %d\n", handle);
        return -1;
    }
    slot = &D_004430C0[handle];
    if (slot->unk0 == NULL) {
        func_00121FE8("B3D_SceneReplaceTexture::clump == NULL Error %d\n", handle);
        return -1;
    }
    if (texDic >= D_00443104) {
        func_00121FE8("B3D_SceneReplaceTexture::texDic Error %d\n", texDic);
        return -1;
    }
    if (texDic < 0) {
        RwTexDictionarySetCurrent(NULL);
    } else {
        RwTexDictionarySetCurrent(D_004430D4[texDic].unk0);
    }
    RpWorldForAllMaterials(slot->unk0, func_00120850, &data);
    return 1;
}
