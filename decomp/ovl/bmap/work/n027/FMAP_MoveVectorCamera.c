#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; u8 pad14[0xC]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0xA0]; f32 moveMatrix[4][4]; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
extern void sceVu0CopyVector(f32 v0[4], f32 v1[4]);
/* code */
/* Turns a stick/key vector into camera-relative space; returns 1 if the camera matrix was used. */
s32 FMAP_MoveVectorCamera(f32 dst[4], f32 src[4])
{
    s32 rotated;

    if (FMAP_glb_camera.moved) {
        sceVu0ApplyMatrix(dst, FMAP_glb_camera.moveMatrix, src);
        rotated = 1;
    } else {
        sceVu0CopyVector(dst, src);
        rotated = 0;
    }
    return rotated;
}
