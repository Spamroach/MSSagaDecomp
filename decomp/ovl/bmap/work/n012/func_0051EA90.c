#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtSceneB3dCamera { u8 pad0[0x11]; s8 unk11; u8 pad12[2]; B3dMatrix *matrix; u8 pad18[8]; s16 flags; s16 anime; f32 animeTime; f32 animeEnd; f32 unk2C; f32 animeSpeed; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; u8 pad44[8]; u8 fadeR; u8 fadeG; u8 fadeB; u8 pad4F; s32 unk50; f32 fogPlane; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; } EvtSceneB3dCamera;
/* code */
/* Sets the screen fade colour of the event camera (black, white or red) for fade mode `mode`. */
void func_0051EA90(s32 mode)
{
    EvtSceneB3dCamera *camera;

    if (mode < 0) {
        return;
    }
    camera = (EvtSceneB3dCamera *)B3D_GetCamera(3);
    switch (mode) {
    case 0:
    case 2:
    case 11:
    case 13:
        camera->fadeR = 0;
        camera->fadeG = 0;
        camera->fadeB = 0;
        break;
    case 1:
    case 3:
    case 12:
    case 14:
        camera->fadeR = 0xFF;
        camera->fadeG = 0xFF;
        camera->fadeB = 0xFF;
        break;
    case 4:
    case 15:
        camera->fadeR = 0xFF;
        break;
    }
}
