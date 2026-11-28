#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; s32 animFrame; f32 animDuration; s32 unk2C; f32 animSpeed; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } SecCamera;
typedef struct SecCameraData { u8 pad0[2]; s8 kind; u8 pad3; B3dV3d pos; f32 quatX; f32 quatY; f32 quatZ; f32 quatW; f32 fov; s16 nearClip; s16 farClip; s16 frames; u8 pad2A[2]; } SecCameraData;
extern void SES_SetModelStatusPosition(u8 mode);
extern SecCameraData D_0059EAB8[];
extern s32 D_005ED130;
extern s32 D_005ED138;
extern s32 D_005ED13C;
extern s32 D_005ED140;
extern s32 D_005ED148;
extern s32 D_005ED14C;
extern s32 D_005ED150;
extern s32 D_005ED154;
/* code */
/* Switches camera 3 to the fixed command camera (stops its animation) and resets the command selection state. */
void SEC_SetCommandCamera(void)
{
    s32 cameraNo;
    SecCamera *camera;
    B3dV3d *pos;
    f32 fovTan;

    cameraNo = D_005ED130;
    camera = B3D_GetCamera(3);
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    B3D_CameraResetAnimPos(3);
    camera->unk20 = (camera->unk20 | 1) & ~0x80;
    B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                            D_0059EAB8[cameraNo].quatZ, D_0059EAB8[cameraNo].quatW);
    pos = &camera->matrix->pos;
    pos->x = D_0059EAB8[cameraNo].pos.x;
    pos->y = D_0059EAB8[cameraNo].pos.y;
    pos->z = D_0059EAB8[cameraNo].pos.z;
    camera->animSpeed = 1.0f;
    camera->unk22 = -1;
    camera->animFrame = 0;
    camera->animDuration = 0.0f;
    camera->unk2C = 0;
    camera->unk34 = D_0059EAB8[cameraNo].nearClip;
    camera->unk38 = D_0059EAB8[cameraNo].farClip;
    fovTan = tan(D_0059EAB8[cameraNo].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk48 = 0.0f;
    camera->unk3C = fovTan;
    camera->unk44 = 0.0f;
    camera->unk40 = fovTan / 1.3333334f;
    D_005ED138 = -1;
    D_005ED13C = -1;
    D_005ED140 = -1;
    D_005ED148 = -1;
    D_005ED14C = -1;
    D_005ED150 = -1;
    if (D_005ED154 == 1) {
        SES_SetModelStatusPosition(0xFF);
        D_005ED154 = 0;
    }
}
