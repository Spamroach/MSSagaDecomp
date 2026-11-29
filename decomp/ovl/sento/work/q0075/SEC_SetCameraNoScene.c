#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; f32 animFrame; f32 animDuration; f32 unk2C; f32 animSpeed; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } SecCamera;
/* code */
/* Stops the camera task and animation of the battle camera (camera 3) and resets it to the default view at the origin. */
void SEC_SetCameraNoScene(void)
{
    SecCamera *camera;
    B3dV3d *pos;

    camera = B3D_GetCamera(3);
    if (D_005ED02C != NULL) {
        SYS_DelTask(D_005ED02C);
        D_005ED02C = NULL;
    }
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    camera->unk11 = -1;
    B3D_QuatConvertToMatrix(camera->matrix, 0.0f, 0.0f, 0.0f, 0.0f);
    pos = &camera->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    camera->unk22 = -1;
    camera->animFrame = 0.0f;
    camera->animDuration = 0.0f;
    camera->unk2C = 0.0f;
    camera->animSpeed = 0.0f;
    camera->unk34 = 1.0f;
    camera->unk38 = 1000.0f;
    camera->unk3C = tan(54.432 * 3.1415927f / 180.0f * 0.5f);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
}
