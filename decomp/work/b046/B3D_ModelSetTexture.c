#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Looks up a named texture in a texture dictionary slot and applies it to a material of every atomic of a model. */
s32 B3D_ModelSetTexture(s32 texDic, const char *name, s32 handle, s32 material)
{
    B3dModel *model;
    void *texture;
    B3dTexMaterialArg arg;

    if (handle < 0 || handle >= D_004430F4) {
        func_00121FE8("B3D_ModelSetTextureDic::handle error\n");
        return -1;
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump == NULL) {
        func_00121FE8("B3D_ModelSetTextureDic::handle error\n");
        return -1;
    }
    if (D_004430D4[texDic].unk0 == NULL) {
        func_00121FE8("B3D_ModelSetTextureDic::handle error\n");
        return -1;
    }
    texture = RwTexDictionaryFindNamedTexture(D_004430D4[texDic].unk0, name);
    if (texture == NULL) {
        func_00121FE8("B3D_ModelSetTextureDic::texture name error\n");
        return -1;
    }
    arg.texture = texture;
    arg.material = material;
    RpClumpForAllAtomics(model->clump, func_00120628, &arg);
    return 1;
}
