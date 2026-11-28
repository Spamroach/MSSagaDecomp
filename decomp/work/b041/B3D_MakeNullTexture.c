#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwTexture {
    u8 pad[0x50];
    u32 filterAddressing;
} B3dRwTexture;
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; u16 width; u16 height; void *raster; void *subRaster; B3dRwTexture *texture; } B3dTexture;
extern void *RwTexDictionarySetCurrent(void *dict);
extern B3dRwTexture *RwTextureCreate(void *raster);
/* "texture Addresshing mode Error\n": literal owned by B3D_SetImageTexture (shared in the original unit) */
extern const char D_003B4428[];
/* code */
/* Creates an empty texture (raster + texture, contents undefined) in texture slot `handle` or the first free one. */
s32 B3D_MakeNullTexture(s32 depth, s16 width, s16 height, s32 addressMode, s32 filterMode, s32 handle)
{
    B3dTexture *entry;
    s32 rasterFlags;
    s32 i;

    if (handle >= D_00443100) {
        func_00121FE8("B3D_MakeMovieTexture::handle = %d \n", handle);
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
            func_00121FE8("B3D_MakeMovieTexture::No Space Texture\n");
            return -1;
        }
    }
    entry = &((B3dTexture *)D_004430D0)[handle];
    if (entry->raster != NULL || entry->texture != NULL) {
        func_00121FE8("B3D_MakeMovieTexture::textureData Used\n");
        return -1;
    }
    RwTexDictionarySetCurrent(NULL);
    rasterFlags = 4; /* rwRASTERTYPETEXTURE */
    if (depth == 4) {
        rasterFlags |= 0x4500;
    } else if (depth == 8) {
        rasterFlags |= 0x2500;
    } else if (depth == 16) {
        rasterFlags |= 0x100;
    } else if (depth == 24) {
        rasterFlags |= 0x600;
    } else {
        rasterFlags |= 0x500;
    }
    entry->raster = RwRasterCreate(width, height, depth, rasterFlags);
    entry->width = func_00121F00(width);
    entry->height = func_00121F00(height);
    if (entry->raster == NULL) {
        func_00121FE8("B3D_MakeMovieTexture::RwRasterCreate error\n");
        return -1;
    }
    entry->texture = RwTextureCreate(entry->raster);
    if (entry->texture == NULL) {
        func_00121FE8("B3D_MakeMovieTexture::RwTextureCreate error\n");
        RwRasterDestroy(entry->raster);
        return -1;
    }
    if (addressMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x1100;
    } else if (addressMode == 1) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x3300;
    } else {
        func_00121FE8(D_003B4428);
    }
    if (filterMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 1;
    } else {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 2;
    }
    entry->type = 3;
    entry->unk1 = -1;
    entry->locked = 0;
    entry->unk2 = 0;
    return handle;
}
