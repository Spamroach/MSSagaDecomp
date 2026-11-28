#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern B3dV3d *RwV3dTransformPoint(B3dV3d *out, const B3dV3d *in, const B3dMatrix *matrix);
/* code */
/* Projects a world position to 512x448 screen coordinates with camera 3; returns 0 if it is behind the camera. */
s32 func_00582450(B3dV3d *pos, s32 *screen)
{
    B3dV3d view;
    B3dCamera *camera;
    s32 visible;

    camera = B3D_GetCamera(3);
    if (camera == NULL || camera->camera == NULL) {
        screen[1] = 0;
        screen[0] = 0;
        return 0;
    }
    /* the RwCamera's view matrix */
    RwV3dTransformPoint(&view, pos, (B3dMatrix *)((u8 *)camera->camera + 0x20));
    screen[0] = view.x / view.z * 512.0f;
    screen[1] = view.y / view.z * 448.0f;
    visible = 1;
    if (view.z < 0.0f) {
        visible = 0;
    }
    return visible;
}
