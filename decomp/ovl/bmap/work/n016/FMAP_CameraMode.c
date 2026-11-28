#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
/* code */
/* Sets the field camera mode and restarts its movement. */
void FMAP_CameraMode(s32 mode)
{
    FMAP_glb_camera.mode = mode;
    FMAP_glb_camera.moved = 0;
}
