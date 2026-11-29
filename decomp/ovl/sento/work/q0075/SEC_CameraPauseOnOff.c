#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; f32 animFrame; f32 animDuration; f32 unk2C; f32 animSpeed; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } SecCamera;
extern void SEC_CameraPauseOnOff(s8 run);
/* code */
/* Pauses the battle camera animation (run == 0) or resumes it at the camera task's base speed. */
void SEC_CameraPauseOnOff(s8 run)
{
    SecCamera *camera;
    f32 speed;

    camera = B3D_GetCamera(3);
    if (run == 0) {
        camera->animSpeed = 0.0f;
    } else {
        if (D_005ED02C != NULL) {
            speed = ((SecCameraTaskWork *)D_005ED02C->state)->speed;
        } else {
            speed = 1.0f;
        }
        camera->animSpeed = speed;
    }
}
