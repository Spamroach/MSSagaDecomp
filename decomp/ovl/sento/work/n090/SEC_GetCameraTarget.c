#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCameraData { s16 dataNo; s8 kind; u8 pad3; B3dV3d pos; f32 quatX; f32 quatY; f32 quatZ; f32 quatW; f32 fov; s16 nearClip; s16 farClip; s16 frames; u8 pad2A[2]; } SecCameraData;
extern SecCameraData D_0059EAB8[];
/* code */
/* Returns the target kind of a camera table entry. */
s8 SEC_GetCameraTarget(u16 cameraNo)
{
    return D_0059EAB8[cameraNo].kind;
}
