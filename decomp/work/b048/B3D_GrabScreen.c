#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
/* RwGlobals' memory functions (RwMalloc/RwFree) at 0x134. */
typedef struct B3dRwMemGlobals { u8 pad0[0x134]; void *(*rwmalloc)(u32 size, u32 hint, u32 type); void (*rwfree)(void *mem); } B3dRwMemGlobals;
typedef struct B3dRwImage {
    s32 flags;
    s32 width;
    s32 height;
    s32 depth;
} B3dRwImage;
typedef struct B3dGrabRaster { struct B3dGrabRaster *parent; u8 *cpPixels; u8 *palette; s32 width; s32 height; s32 depth; } B3dGrabRaster;
typedef struct B3dGrabRwCamera { u8 pad0[0x60]; B3dGrabRaster *frameBuffer; } B3dGrabRwCamera;
extern void *RwRasterLock(void *raster, u8 level, s32 lockMode);
extern s32 RwRasterUnlock(void *raster);
extern B3dRwImage *RwImageCreate(s32 width, s32 height, s32 depth);
extern B3dRwImage *RwImageAllocatePixels(B3dRwImage *image);
extern B3dRwImage *RwImageSetFromRaster(B3dRwImage *image, void *raster);
extern void *RwRasterSetFromImage(void *raster, B3dRwImage *image);
extern s32 RwImageDestroy(B3dRwImage *image);
extern s32 RpSkyTexCacheFlush(void);
/* code */
/* Copies the camera's frame buffer into its grab texture's raster through a temporary image. */
void B3D_GrabScreen(s32 handle)
{
    B3dCamera *cam;
    B3dGrabRaster *raster;
    B3dTexture *tex;
    B3dRwImage *image;
    u8 *pixels;
    u8 *savedPixels;
    s32 width;
    s32 height;

    cam = &((B3dCamera *)D_004430DC)[handle];
    raster = ((B3dGrabRwCamera *)cam->camera)->frameBuffer;
    tex = &((B3dTexture *)D_004430D0)[cam->grabTexture];
    if (raster != NULL) {
        width = raster->width;
        height = raster->height;
        savedPixels = raster->cpPixels;
        pixels = ((B3dRwMemGlobals *)&ourGlobals)->rwmalloc(width * height * (raster->depth >> 3), 0xFFFFFFFF, 0x14);
        if (pixels != NULL) {
            raster->cpPixels = pixels;
            if (RwRasterLock(raster, 0, 2) == NULL) {
                func_00121FE8("B3D_GrabScreen::RwRasterLock error\n");
                raster->cpPixels = savedPixels;
                ((B3dRwMemGlobals *)&ourGlobals)->rwfree(pixels);
            } else {
                image = RwImageCreate(width, height, raster->depth);
                if (image != NULL) {
                    RwImageAllocatePixels(image);
                    RwImageSetFromRaster(image, raster);
                    RwRasterUnlock(raster);
                    raster->cpPixels = savedPixels;
                    ((B3dRwMemGlobals *)&ourGlobals)->rwfree(pixels);
                    RwRasterSetFromImage(tex->raster, image);
                    RwImageDestroy(image);
                    RpSkyTexCacheFlush();
                    cam->unk1C = 0;
                } else {
                    func_00121FE8("B3D_GrabScreen::image == NULL\n");
                    RwRasterUnlock(raster);
                    raster->cpPixels = savedPixels;
                    ((B3dRwMemGlobals *)&ourGlobals)->rwfree(pixels);
                }
            }
        } else {
            func_00121FE8("B3D_GrabScreen::pixels == NULL\n");
        }
    } else {
        func_00121FE8("B3D_GrabScreen::camRas == NULL\n");
    }
}
