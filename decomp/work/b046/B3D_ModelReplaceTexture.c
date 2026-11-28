#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RwTexDictionarySetCurrent(void *dict);
/* code */
/* Re-resolves the textures of every atomic of a model from the given texture dictionary slot. */
s32 B3D_ModelReplaceTexture(s32 name, s32 texDic, s32 handle)
{
    B3dModel *model;

    if (handle < 0 || handle >= D_004430F4) {
        func_00121FE8("B3D_ModelReplaceTexture::modelHandle Error %d\n", handle);
        return -1;
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump == NULL) {
        func_00121FE8("B3D_ModelReplaceTexture::clump == NULL Error %d\n", handle);
        return -1;
    }
    if (texDic >= D_00443104 || texDic < 0) {
        func_00121FE8("B3D_ModelReplaceTexture::texDic Error %d\n", texDic);
        return -1;
    }
    if (D_004430D4[texDic].unk0 == NULL) {
        func_00121FE8("B3D_ModelReplaceTexture::texDic Error %d\n", texDic);
    }
    RwTexDictionarySetCurrent(D_004430D4[texDic].unk0);
    RpClumpForAllAtomics(model->clump, func_00120810, &name);
    return 1;
}
