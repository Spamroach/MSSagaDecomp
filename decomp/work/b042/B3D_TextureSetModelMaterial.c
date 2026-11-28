#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; s32 unk4; void *raster; void *subRaster; void *texture; } B3dTexture;
typedef struct B3dTexMaterialArg { void *texture; s32 material; } B3dTexMaterialArg;
typedef struct B3dModel { s32 unk0; void *clump; u8 pad8[0x74]; } B3dModel;
extern void func_00121FE8(const char *fmt, ...);
extern B3dTexture *D_004430D0;
extern s32 D_00443100;
extern B3dModel *D_004430C4;
extern s32 D_004430F4;
extern void *func_00120628(void *atomic, void *data);
extern void *RpClumpForAllAtomics(void *clump, void *(*callback)(void *atomic, void *data), void *data);
/* code */
/* Applies a texture slot's texture to a material of every atomic in a model's clump; 1 on success, -1 on error. */
s32 B3D_TextureSetModelMaterial(s32 modelHn, s32 material, s32 textureHn)
{
    B3dTexture *tex;
    B3dModel *model;
    B3dTexMaterialArg arg;

    if (textureHn < 0 || textureHn >= D_00443100) {
        func_00121FE8("B3D_TextureSetModelMaterial::textureHn Error %d \n", textureHn);
        return -1;
    }
    tex = &D_004430D0[textureHn];
    if (tex->raster == NULL || tex->type == 2) {
        func_00121FE8("B3D_TextureSetModelMaterial::dataType or raster Error \n");
        return -1;
    }
    if (modelHn >= 0 && modelHn < D_004430F4) {
        model = &D_004430C4[modelHn];
        if (model->clump != NULL) {
            arg.texture = tex->texture;
            arg.material = material;
            RpClumpForAllAtomics(model->clump, func_00120628, &arg);
            return 1;
        }
    }
    func_00121FE8("B3D_TextureSetModelMaterial::modelHn Error %d \n", modelHn);
    return -1;
}
