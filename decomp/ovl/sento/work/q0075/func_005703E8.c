#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; f32 animFrame; f32 animDuration; f32 unk2C; f32 animSpeed; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } SecCamera;
typedef struct SecCameraData { s16 dataNo; s8 kind; s8 unk3; B3dV3d pos; f32 quatX; f32 quatY; f32 quatZ; f32 quatW; f32 fov; s16 nearClip; s16 farClip; s16 frames; u8 pad2A[2]; } SecCameraData;
/* code */
/* Starts a battle camera: places camera 3 from the camera table relative to the unit selected by mode (mirrored or turned around where needed), loads its animation and registers the camera task. */
void func_005703E8(u16 cameraNo, s32 dataNo, u16 mode)
{
    B3dV3d basePos;
    B3dV3d axis = { 0.0f, 1.0f, 0.0f };
    SecCamera *camera;
    s32 turn;
    s32 anim;
    s32 handle;
    B3dV3d *pos;
    Task *task;
    SecCameraTaskWork *work;
    f32 speed;

    camera = B3D_GetCamera(3);
    if (D_005ED02C != NULL) {
        SYS_DelTask(D_005ED02C);
        D_005ED02C = NULL;
    }
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    turn = 0;
    if (D_0059EAB8[cameraNo].kind == 0) {
        basePos.x = 0.0f;
        basePos.y = 0.0f;
        basePos.z = 0.0f;
    } else {
        switch (mode) {
        case 0:
        case 1:
        case 2:
            turn = 1;
            SES_GetModelPosition(mode, &basePos);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            if ((cameraNo >= 0x10 && cameraNo < 0x15) || cameraNo == 0x73) {
                turn = 2;
            }
            if (cameraNo == 0x166) {
                SES_GetModelTagPosition(mode, 2, &basePos);
            } else {
                SES_GetModelPosition(mode, &basePos);
            }
            break;
        case 11:
        case 12:
        case 13:
            basePos.x = 0.0f;
            basePos.y = 0.0f;
            basePos.z = 0.0f;
            break;
        case 14:
        case 15:
        case 16:
            turn = 1;
            SES_GetModelStandPosition(mode - 0xE, &basePos);
            break;
        }
    }
    if (D_0059EAB8[cameraNo].dataNo != -1) {
        handle = FIFO_GetHandle(DISC_GetFifoId(dataNo));
        FIFO_LockMemory(handle);
        anim = B3D_SetAnimation(FIFO_GetAddress(handle), 2);
        FIFO_UnLockMemory(handle);
        FIFO_OpenMemory(handle);
    } else {
        anim = -1;
    }
    if (D_0059EAB8[cameraNo].unk3 == 0) {
        camera->unk20 &= ~0x80;
    } else {
        camera->unk20 |= 0x80;
    }
    if (turn == 2) {
        B3D_QuatConvertToMatrix(camera->matrix, -D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                                D_0059EAB8[cameraNo].quatZ, -D_0059EAB8[cameraNo].quatW);
        pos = &camera->matrix->pos;
        pos->x = -D_0059EAB8[cameraNo].pos.x + basePos.x;
        pos->y = D_0059EAB8[cameraNo].pos.y + basePos.y;
        pos->z = D_0059EAB8[cameraNo].pos.z + basePos.z;
    } else {
        B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                                D_0059EAB8[cameraNo].quatZ, D_0059EAB8[cameraNo].quatW);
        pos = &camera->matrix->pos;
        pos->x = D_0059EAB8[cameraNo].pos.x + basePos.x;
        pos->y = D_0059EAB8[cameraNo].pos.y + basePos.y;
        pos->z = D_0059EAB8[cameraNo].pos.z + basePos.z;
        if (turn == 1) {
            B3D_RotateObject((B3dRwMatrix *)camera->matrix, &basePos, &axis, 0.5f, 1);
        }
    }
    camera->unk22 = anim;
    camera->animFrame = 0.0f;
    if (camera->unk22 == -1) {
        camera->animDuration = 0.0f;
    } else {
        camera->animDuration = B3D_GetAnimationDuration(camera->unk22);
    }
    camera->animSpeed = 1.0f;
    camera->unk2C = 0.0f;
    camera->unk34 = D_0059EAB8[cameraNo].nearClip;
    camera->unk38 = D_0059EAB8[cameraNo].farClip;
    camera->unk3C = tan(D_0059EAB8[cameraNo].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
    if (camera->unk22 != -1) {
        task = SYS_RgstTask(func_00570878, 0x10, 0xFF);
        work = (SecCameraTaskWork *)task->state;
        D_005ED02C = task;
        D_005ED034 = 0;
        speed = camera->animDuration / D_0059EAB8[cameraNo].frames;
        work->cameraNo = cameraNo;
        work->step = 0;
        work->speed = speed;
        camera->animSpeed = speed;
    } else {
        D_005ED034 = 1;
        D_005ED02C = NULL;
    }
}
