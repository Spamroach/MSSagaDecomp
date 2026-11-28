#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwTexture {
    u8 pad[0x50];
    u32 filterAddressing;
} B3dRwTexture;
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; u16 width; u16 height; void *raster; void *subRaster; B3dRwTexture *texture; } B3dTexture;
typedef struct B3dRwImage {
    s32 flags;
    s32 width;
    s32 height;
    s32 depth;
} B3dRwImage;
extern void *RwTexDictionarySetCurrent(void *dict);
extern B3dRwImage *RwImageStreamRead(void *stream);
extern void *RwRasterSetFromImage(void *raster, B3dRwImage *image);
extern s32 RwImageDestroy(B3dRwImage *image);
extern B3dRwTexture *RwTextureCreate(void *raster);
/* code */
/* Builds a raster + texture in texture slot `handle` (or the first free one) from an RwImage chunk in memory. */
s32 B3D_SetImageTexture(s32 *chunk, s32 addressMode, s32 filterMode, s32 depth, s32 handle)
{
    B3dRwMemory mem;
    B3dTexture *entry;
    B3dRwImage *image;
    void *stream;
    s32 rasterFlags;
    s32 i;

    if (handle >= D_00443100) {
        func_00121FE8("B3D_ImageToTexture::handle = %d \n", handle);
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
            func_00121FE8("B3D_ImageToTexture::No Space Texture\n");
            return -1;
        }
    }
    entry = &((B3dTexture *)D_004430D0)[handle];
    if (entry->raster != NULL || entry->texture != NULL) {
        func_00121FE8("B3D_ImageToTexture::textureData Used\n");
        return -1;
    }
    RwTexDictionarySetCurrent(NULL);
    mem.start = chunk;
    mem.length = chunk[1] + 0xC;
    stream = RwStreamOpen(3, 1, &mem);
    if (stream == NULL) {
        func_00121FE8("B3D_ImageToTexture::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x18, NULL, NULL) == 0) {
        func_00121FE8("B3D_ImageToTexture::RwStreamFindChunkerror\n");
        return -1;
    }
    image = RwImageStreamRead(stream);
    RwStreamClose(stream, &mem);
    if (image == NULL) {
        func_00121FE8("B3D_ImageToTexture::RwImageStreamRead error\n");
        return -1;
    }
    if (func_00121F00(image->width) != image->width) {
        func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
    }
    if (func_00121F00(image->height) != image->height) {
        func_00121FE8("B3D_ImageToTexture::height error = %d \n", handle);
    }
    if (depth == -1) {
        depth = image->depth;
    }
    rasterFlags = 4; /* rwRASTERTYPETEXTURE */
    if (depth == 4) {
        rasterFlags |= 0x4500;
        if (image->width & 7) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else if (depth == 8) {
        rasterFlags |= 0x2500;
        if (image->width & 7) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else if (depth == 16) {
        rasterFlags |= 0x100;
        if (image->width & 3) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else if (depth == 24) {
        rasterFlags |= 0x600;
        if (image->width & 7) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    } else {
        rasterFlags |= 0x500;
        if (image->width & 1) {
            func_00121FE8("B3D_ImageToTexture::width error handle = %d\n", handle);
        }
    }
    entry->raster = RwRasterCreate(image->width, image->height, depth, rasterFlags);
    if (entry->raster == NULL) {
        func_00121FE8("B3D_SetImageTexture::RwRasterCreate error\n");
        RwImageDestroy(image);
        return -1;
    }
    entry->width = func_00121F00(image->width);
    entry->height = func_00121F00(image->height);
    if (RwRasterSetFromImage(entry->raster, image) == NULL) {
        func_00121FE8("B3D_SetImageTexture::RwRasterSetFromImage error\n");
        RwImageDestroy(image);
        RwRasterDestroy(entry->raster);
        entry->raster = NULL;
        return -1;
    }
    RwImageDestroy(image);
    entry->texture = RwTextureCreate(entry->raster);
    if (entry->texture == NULL) {
        func_00121FE8("B3D_SetImageTexture::RwTextureCreate error\n");
        RwRasterDestroy(entry->raster);
        return -1;
    }
    if (addressMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x1100;
    } else if (addressMode == 1) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFF00FF) | 0x3300;
    } else {
        func_00121FE8("texture Addresshing mode Error\n");
    }
    if (filterMode == 0) {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 1;
    } else {
        entry->texture->filterAddressing = (entry->texture->filterAddressing & 0xFFFFFF00) | 2;
    }
    entry->unk2 = 0;
    entry->subRaster = NULL;
    entry->type = 0;
    entry->locked = 0;
    entry->unk1 = -1;
    return handle;
}
