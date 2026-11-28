#include "common.h"
#include "game_decls.h"
/* decls */
extern double tan(double x);
/* code */
/* Converts a field-of-view angle (degrees) and aspect ratio into the camera view window half-sizes. */
s32 B3D_AngleToViewWindow(f32 *viewX, f32 *viewY, f32 angle, f32 aspect)
{
    f32 size;

    size = tan(angle * 3.1415927f / 180.0f * 0.5f);
    if (aspect > 1.0f) {
        *viewX = size;
        *viewY = size / aspect;
    } else {
        *viewY = size;
        *viewX = size * aspect;
    }
    return 0;
}
