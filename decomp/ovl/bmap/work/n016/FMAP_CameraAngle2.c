#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
/* code */
/* Sets the field camera distance, angle, speed (percent) and field of view; negative values keep the old setting. */
void FMAP_CameraAngle2(s16 dist, s16 angle, s16 speed, s16 fov)
{
    f32 fovf;

    if (dist >= 0) {
        FMAP_glb_camera.dist = dist;
    }
    if (angle >= 0) {
        FMAP_glb_camera.angle = angle;
        FMAP_glb_camera.moved = 0;
    }
    if (speed > 0) {
        FMAP_glb_camera.speed = 1.0f / (speed / 100.0f);
    }
    fovf = fov;
    FMAP_glb_camera.fov = fovf / 100.0;
}
