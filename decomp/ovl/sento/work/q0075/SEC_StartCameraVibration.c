#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; f32 animFrame; f32 animDuration; f32 unk2C; f32 animSpeed; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } SecCamera;
typedef struct SecVibrationWork { B3dV3d basePos; B3dV3d amplitude; B3dV3d decay; s16 frames; s16 count; s8 signX; s8 signY; s8 signZ; u8 pad2B; } SecVibrationWork;
extern Task *D_005ED030;
extern void func_00571448(Task *task);
extern void SEC_StartCameraVibration(s32 frames);
/* code */
/* Starts (or restarts) the camera shake task: remembers the camera position and picks random amplitudes that decay over the given number of frames. */
void SEC_StartCameraVibration(s32 frames)
{
    B3dMatrix *matrix;
    B3dV3d *pos;
    SecVibrationWork *work;

    matrix = ((SecCamera *)B3D_GetCamera(3))->matrix;
    pos = &matrix->pos;
    if (D_005ED030 == NULL) {
        D_005ED030 = SYS_RgstTask(func_00571448, sizeof(SecVibrationWork), 0xFF);
    }
    work = (SecVibrationWork *)D_005ED030->state;
    work->frames = frames;
    work->count = 0;
    work->basePos.x = pos->x;
    work->basePos.y = pos->y;
    work->basePos.z = pos->z;
    work->amplitude.x = ((RND_Godo0() >> 8) * 3 >> 24) * 0.2 + 1.0;
    work->amplitude.y = ((RND_Godo0() >> 8) * 3 >> 24) * 0.2 + 1.0;
    work->amplitude.z = ((RND_Godo0() >> 8) * 3 >> 24) * 0.2 + 1.0;
    work->decay.x = work->amplitude.x / frames;
    work->decay.y = work->amplitude.y / frames;
    work->decay.z = work->amplitude.z / frames;
    work->signX = RND_Godo0() >> 31;
    work->signY = RND_Godo0() >> 31;
    work->signZ = RND_Godo0() >> 31;
}
