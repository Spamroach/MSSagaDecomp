#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; s32 unk4; void *raster; void *subRaster; void *texture; } B3dTexture;
typedef struct B3dTexMaterialArg { void *texture; s32 material; } B3dTexMaterialArg;
extern void func_00121FE8(const char *fmt, ...);
extern B3dTexture *D_004430D0;
extern s32 D_00443100;
extern void **D_004430C0;
extern s32 D_004430F0;
extern void *func_00120748(void *material, void *data);
extern void *RpWorldForAllMaterials(void *world, void *(*callback)(void *material, void *data), void *data);
/* code */
/* Applies a texture slot's texture to a material of every material in a scene's world; 1 on success, -1 on error. */
s32 B3D_TextureSetSceneMaterial(s32 sceneHn, s32 material, s32 textureHn)
{
    B3dTexture *tex;
    void **world;
    B3dTexMaterialArg arg;

    if (textureHn < 0 || textureHn >= D_00443100) {
        func_00121FE8("B3D_TextureSetSceneMaterial::textureHn Error %d \n", textureHn);
        return -1;
    }
    tex = &D_004430D0[textureHn];
    if (tex->raster == NULL || tex->type == 2) {
        func_00121FE8("B3D_TextureSetSceneMaterial::dataType or raster Error \n");
        return -1;
    }
    if (sceneHn >= 0 && sceneHn < D_004430F0) {
        world = &D_004430C0[sceneHn];
        if (*world != NULL) {
            arg.texture = tex->texture;
            arg.material = material;
            RpWorldForAllMaterials(*world, func_00120748, &arg);
            return 1;
        }
    }
    func_00121FE8("B3D_TextureSetSceneMaterial:: sceneHn error %d \n", sceneHn);
    return -1;
}
