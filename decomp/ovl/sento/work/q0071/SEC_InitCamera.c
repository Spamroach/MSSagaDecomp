#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005ED038;
extern s32 D_005ED144;
/* code */
/* Creates the battle camera (camera 3) with default placement and lens, and clears the camera work and the registered-camera table. */
void SEC_InitCamera(void)
{
    SecCamera *camera;
    B3dV3d *pos;
    s32 i;
    s64 none; /* "no entry" marker; 64-bit so the 32-bit -1 stores do not share its register */

    none = -1;
    B3D_CreateCamera(3);
    camera = B3D_GetCamera(3);
    camera->unk11 = 0;
    camera->unk12 = none;
    camera->unk20 = 0xE;
    B3D_QuatConvertToMatrix(camera->matrix, 0.0f, 0.0f, 0.0f, 0.0f);
    pos = &camera->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    camera->unk22 = none;
    *(f32 *)&camera->animFrame = 0.0f;
    camera->animDuration = 0.0f;
    *(f32 *)&camera->unk2C = 0.0f;
    camera->animSpeed = 0.0f;
    camera->unk34 = 1.0f;
    camera->unk38 = 1000.0f;
    camera->unk3C = tan(54.432 * 3.1415927f / 180.0 * 0.5);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
    D_005ED02C = NULL;
    D_005ED038 = 0;
    D_005ED034 = 0;
    D_005ED130 = -1;
    D_005ED138 = -1;
    D_005ED13C = -1;
    D_005ED140 = -1;
    D_005ED144 = -1;
    D_005ED148 = -1;
    D_005ED14C = -1;
    D_005ED150 = -1;
    D_005ED154 = 0;
    for (i = 0; i < 20; i++) {
        D_005ED040[i].dataNo = -1;
        D_005ED040[i].cameraNo = -1;
        D_005ED040[i].unk7 = none;
        D_005ED040[i].loaded = none;
        D_005ED040[i].kind = none;
        D_005ED040[i].unk9 = none;
    }
}
