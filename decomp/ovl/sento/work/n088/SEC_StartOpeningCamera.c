#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; s32 animFrame; f32 animDuration; s32 unk2C; f32 animSpeed; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } SecCamera;
typedef struct SecCameraData { u8 pad0[2]; s8 kind; u8 pad3; B3dV3d pos; f32 quatX; f32 quatY; f32 quatZ; f32 quatW; f32 fov; s16 nearClip; s16 farClip; s16 frames; u8 pad2A[2]; } SecCameraData;
typedef struct SecOpeningCamera { s32 cameraNo; s32 nextCamera; u8 pad8[0x40]; } SecOpeningCamera;
typedef struct SecCameraTaskWork { u8 pad0[4]; f32 speed; s32 cameraNo; s32 step; } SecCameraTaskWork;
extern void SES_GetModelPosition(u8 slot, B3dV3d *out);
extern s32 func_00570A70(u16 kind, u16 slot, s16 arg2);
extern void func_00570878(Task *task);
extern SecCameraData D_0059EAB8[];
extern SecOpeningCamera D_005A29C0[];
extern Task *D_005ED02C;
extern s32 D_005ED130;
/* code */
/* Starts the battle opening camera: picks the camera of the opening (or the one following the unit it focuses on), sets camera 3 up and registers the camera task. */
void SEC_StartOpeningCamera(void)
{
    s32 opCamera;
    s32 cameraNo;
    SecCamera *camera;
    B3dV3d *pos;
    s32 i;
    s32 slot;
    B3dV3d modelPos;
    Task *task;
    SecCameraTaskWork *work;
    f32 speed;

    opCamera = SLC_GetOPCamera();
    if (opCamera >= 10) {
        cameraNo = D_005A29C0[opCamera - 10].cameraNo;
        D_005ED130 = D_005A29C0[opCamera - 10].nextCamera;
    } else {
        D_005ED130 = 0x9B;
        cameraNo = opCamera + 5;
    }
    camera = B3D_GetCamera(3);
    camera->unk20 |= 1;
    B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                            D_0059EAB8[cameraNo].quatZ, D_0059EAB8[cameraNo].quatW);
    pos = &camera->matrix->pos;
    pos->x = D_0059EAB8[cameraNo].pos.x;
    pos->y = D_0059EAB8[cameraNo].pos.y;
    pos->z = D_0059EAB8[cameraNo].pos.z;
    if (D_0059EAB8[cameraNo].kind == 1) {
        for (i = 0; i < 6; i++) {
            if (((u16 *)0x01FEFF60)[i * 8] != 0xFFFF) {
                slot = i + 6;
                if (cameraNo == func_00570A70(0x14, slot, 0)) {
                    SES_GetModelPosition(slot, &modelPos);
                    pos->x = D_0059EAB8[cameraNo].pos.x + modelPos.x;
                    pos->y = D_0059EAB8[cameraNo].pos.y;
                    pos->z = D_0059EAB8[cameraNo].pos.z + modelPos.z;
                    break;
                }
            }
        }
    }
    camera->animFrame = 0;
    camera->unk22 = 2;
    camera->animDuration = B3D_GetAnimationDuration(2);
    camera->animSpeed = 1.0f;
    camera->unk2C = 0;
    camera->unk34 = D_0059EAB8[cameraNo].nearClip;
    camera->unk38 = D_0059EAB8[cameraNo].farClip;
    camera->unk3C = tan(D_0059EAB8[cameraNo].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
    task = SYS_RgstTask(func_00570878, 0x10, 0xFF);
    work = (SecCameraTaskWork *)task->state;
    D_005ED02C = task;
    D_005ED034 = 0;
    speed = camera->animDuration / D_0059EAB8[cameraNo].frames;
    work->cameraNo = cameraNo;
    work->step = 0;
    work->speed = speed;
    camera->animSpeed = speed;
}
