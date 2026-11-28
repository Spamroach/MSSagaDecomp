#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RwGlobalsDevice { u8 pad0[0x18]; f32 zBufferNear; f32 zBufferFar; s32 (*fpRenderStateSet)(s32 state, void *value); s32 (*fpRenderStateGet)(s32 state, void *value); u8 pad28[0xC]; s32 (*fpIm2DRenderIndexedPrimitive)(s32 primType, void *vertices, s32 numVertices, u16 *indices, s32 numIndices); } RwGlobalsDevice;
typedef struct B3dRwRaster { struct B3dRwRaster *parent; u8 pad4[8]; s32 width; s32 height; s32 depth; } B3dRwRaster;
extern B3dV3d *RwV3dTransformPoints(B3dV3d *pointsOut, const B3dV3d *pointsIn, s32 numPoints, const B3dMatrix *matrix);
/* code */
/* Projects world points through a camera's view matrix into screen x/y and device z. */
void B3D_WorldToScreenPos(B3dV3d *screen, B3dV3d *view, const B3dV3d *world, s32 count, s32 camera)
{
    B3dCameraSlot *cam;
    B3dRwRaster *raster;
    f32 farClip;
    f32 nearClip;
    f32 zNear;
    f32 zScale;
    s32 width;
    s32 height;
    s32 texture;
    s32 i;

    cam = &D_004430DC[camera];
    RwV3dTransformPoints(view, world, count, (B3dMatrix *)((u8 *)cam->unk0 + 0x20));
    texture = cam->unk12;
    if (texture == -1) {
        raster = D_00285E6C;
    } else {
        s32 offset = texture * sizeof(B3dTexture);
        B3dTexture *textures = (B3dTexture *)D_004430D0;
        raster = ((B3dRwRaster *)((B3dTexture *)((u8 *)textures + offset))->raster)->parent;
    }
    nearClip = cam->unk34;
    farClip = cam->unk38;
    zNear = ourGlobals.zBufferNear;
    zScale = (ourGlobals.zBufferFar - zNear) / (farClip - nearClip);
    width = raster->width;
    height = raster->height;
    for (i = 0; i < count; i++) {
        screen[i].x = view[i].x / view[i].z * (f32)width;
        screen[i].y = view[i].y / view[i].z * (f32)height;
        screen[i].z = zNear + zScale * (view[i].z - nearClip) * farClip / view[i].z;
    }
}
