#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void FMAP_CameraAngle2(s16 dist, s16 angle, s16 speed, s16 fov);
/* code */
/* Sets the field camera distance, angle and speed with the default field of view. */
void FMAP_CameraAngle(s16 dist, s16 angle, s16 speed)
{
    FMAP_CameraAngle2(dist, angle, speed, 10);
}
