#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwRect { s32 x; s32 y; s32 w; s32 h; } B3dRwRect;
extern void *RwTexDictionarySetCurrent(void *dict);
extern void *RwRasterSubRaster(void *subRaster, void *raster, B3dRwRect *rect);
/* code */
/* Creates a texture slot (a free one if handle < 0) holding sub-rasters of the two frame buffers; returns the handle or -1. */
s32 B3D_MakeSubRaster(s32 x, s32 y, s32 w, s32 h, s32 handle)
{
    B3dRwRect rect;
    B3dTexture *tex;
    s32 i;

    if (handle >= D_00443100) {
        func_00121FE8("B3D_MakeSubRaster::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443100; i++) {
            if (((B3dTexture *)D_004430D0)[i].raster == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_MakeSubRaster::No Space Texture\n");
            return -1;
        }
    }
    RwTexDictionarySetCurrent(NULL);
    tex = &((B3dTexture *)D_004430D0)[handle];
    if (tex->raster != NULL || tex->texture != NULL) {
        func_00121FE8("B3D_MakeSubRaster::textureData Used\n");
        return -1;
    }
    tex->raster = RwRasterCreate(0, 0, 0, 2);
    if (tex->raster == NULL) {
        func_00121FE8("B3D_MakeSubRaster::RwRasterCreate error \n");
        return -1;
    }
    tex->subRaster = RwRasterCreate(0, 0, 0, 1);
    if (tex->subRaster == NULL) {
        func_00121FE8("B3D_MakeSubRaster::RwRasterCreate error \n");
        RwRasterDestroy(tex->raster);
        return -1;
    }
    rect.x = x;
    rect.y = y;
    rect.w = w;
    rect.h = h;
    RwRasterSubRaster(tex->raster, D_00285E6C, &rect);
    RwRasterSubRaster(tex->subRaster, D_00285E70, &rect);
    tex->type = 2;
    tex->unk2 = 0;
    return handle;
}
