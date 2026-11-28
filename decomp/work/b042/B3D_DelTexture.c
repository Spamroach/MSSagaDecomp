#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; s32 unk4; void *raster; void *subRaster; void *texture; } B3dTexture;
extern void func_00121FE8(const char *fmt, ...);
extern B3dTexture *D_004430D0;
extern s32 D_00443100;
extern s32 RpSkyTexCacheRasterLock(void *raster, s32 lock);
extern s32 RwRasterDestroy(void *raster);
extern s32 RwTextureDestroy(void *texture);
/* code */
/* Frees a texture slot: destroys its sub-raster, unlocks and destroys its texture/raster; 1 on success, -1 on error. */
s32 B3D_DelTexture(s32 handle)
{
    B3dTexture *tex;

    if (handle < 0 || handle >= D_00443100) {
        func_00121FE8("B3D_DelRaster:: handle error \n");
        return -1;
    }
    tex = &D_004430D0[handle];
    if (tex->raster == NULL) {
        func_00121FE8("B3D_DelRaster::textureData[handle] == NULL \n");
        return -1;
    }
    if (tex->subRaster != NULL) {
        if (RwRasterDestroy(tex->subRaster) == 1) {
            tex->subRaster = NULL;
        } else {
            func_00121FE8("B3D_DelTexture::RwRasterDestroy error %d\n", handle);
        }
    }
    if (tex->locked != 0) {
        RpSkyTexCacheRasterLock(tex->raster, 0);
        tex->locked = 0;
    }
    if (tex->texture != NULL) {
        if (RwTextureDestroy(tex->texture) != 1) {
            func_00121FE8("B3D_DelTexture::RwRasterDestroy error %d\n", handle);
            return -1;
        }
        tex->raster = NULL;
        tex->texture = NULL;
    }
    if (tex->raster != NULL) {
        if (RwRasterDestroy(tex->raster) != 1) {
            func_00121FE8("B3D_DelTexture::RwRasterDestroy error %d\n", handle);
            return -1;
        }
        tex->raster = NULL;
    }
    tex->unk1 = -1;
    return 1;
}
