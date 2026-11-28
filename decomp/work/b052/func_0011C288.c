#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
typedef struct B3dRwRaster { struct B3dRwRaster *parent; u8 pad4[8]; s32 width; s32 height; s32 depth; } B3dRwRaster;
extern B3dV3d *RwV3dTransformPoints(B3dV3d *pointsOut, const B3dV3d *pointsIn, s32 numPoints, const B3dMatrix *matrix);
extern f32 D_00443140;
extern f32 D_00443148;
extern f32 D_0044314C;
extern f32 D_00443150;
/* code */
/* Transforms points into a camera's view space and projects them to screen x/y and device z. */
void func_0011C288(B3dV3d *screen, B3dV3d *view, const B3dV3d *world, s32 count, s32 camera)
{
    B3dCamera *cam;
    B3dRwRaster *raster;
    s32 texture;
    s32 width;
    s32 height;
    s32 i;

    cam = &((B3dCamera *)D_004430DC)[camera];
    RwV3dTransformPoints(view, world, count, (B3dMatrix *)((u8 *)cam->camera + 0x20));
    texture = cam->unk12;
    if (texture == -1) {
        raster = D_00285E6C;
    } else {
        s32 offset = texture * sizeof(B3dTexture);
        B3dTexture *textures = (B3dTexture *)D_004430D0;
        raster = ((B3dRwRaster *)((B3dTexture *)((u8 *)textures + offset))->raster)->parent;
    }
    width = raster->width;
    height = raster->height;
    for (i = 0; i < count; i++) {
        screen[i].x = view[i].x / view[i].z * (f32)width;
        screen[i].y = view[i].y / view[i].z * (f32)height;
        screen[i].z = D_00443140 + D_00443150 * (view[i].z - D_00443148) * D_0044314C / view[i].z;
    }
}
