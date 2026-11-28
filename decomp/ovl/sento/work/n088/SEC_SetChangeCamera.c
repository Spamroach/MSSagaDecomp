#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; s32 animFrame; f32 animDuration; s32 unk2C; f32 animSpeed; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } SecCamera;
typedef struct SecCameraData { u8 pad0[2]; s8 kind; u8 pad3; B3dV3d pos; f32 quatX; f32 quatY; f32 quatZ; f32 quatW; f32 fov; s16 nearClip; s16 farClip; s16 frames; u8 pad2A[2]; } SecCameraData;
extern SecCameraData D_0059EAB8[];
/* code */
/* Switches camera 3 to the fixed unit-change camera (camera data 2) and stops its animation. */
void SEC_SetChangeCamera(void)
{
    SecCamera *camera;
    B3dV3d *pos;
    f32 fovTan;

    camera = B3D_GetCamera(3);
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    camera->unk20 = (camera->unk20 | 1) & ~0x80;
    B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[2].quatX, D_0059EAB8[2].quatY,
                            D_0059EAB8[2].quatZ, D_0059EAB8[2].quatW);
    pos = &camera->matrix->pos;
    pos->x = D_0059EAB8[2].pos.x;
    pos->y = D_0059EAB8[2].pos.y;
    pos->z = D_0059EAB8[2].pos.z;
    camera->animSpeed = 1.0f;
    camera->unk22 = -1;
    camera->animFrame = 0;
    camera->animDuration = 0.0f;
    camera->unk2C = 0;
    camera->unk34 = D_0059EAB8[2].nearClip;
    camera->unk38 = D_0059EAB8[2].farClip;
    fovTan = tan(D_0059EAB8[2].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk48 = 0.0f;
    camera->unk3C = fovTan;
    camera->unk44 = 0.0f;
    camera->unk40 = fovTan / 1.3333334f;
}
