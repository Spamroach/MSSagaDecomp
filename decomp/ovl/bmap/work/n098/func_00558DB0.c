#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptCameraDef { B3dV3d pos; u8 padC[4]; f32 quat[4]; } CptCameraDef;
extern CptCameraDef D_00596370[];
extern s32 FMAP_getModelTaikei(s16 id);
/* code */
/* Places cockpit camera `camera` at preset `preset` (height adjusted by the body type of model `id`) and sets its view window for distance `dist`. */
void func_00558DB0(s32 camera, s32 id, s32 preset, s32 dist)
{
    B3dCamera *cam;
    CptCameraDef *def;
    B3dV3d *pos;
    f32 ofsY;
    f32 view;

    ofsY = 0.0f;
    switch (FMAP_getModelTaikei(id)) {
    case 1:
        ofsY = -0.05f;
        break;
    case 2:
        ofsY = -0.02f;
        break;
    case 3:
        ofsY = -0.04f;
        break;
    case 6:
        ofsY = 0.05f;
        break;
    case 0:
    case 4:
    case 5:
    case 7:
    case 8:
        ofsY = 0.0f;
        break;
    }
    cam = B3D_GetCamera(camera);
    def = &D_00596370[preset];
    B3D_QuatConvertToMatrix(cam->matrix, def->quat[0], def->quat[1], def->quat[2], def->quat[3]);
    pos = &cam->matrix->pos;
    pos->x = def->pos.x;
    pos->y = def->pos.y + ofsY;
    pos->z = def->pos.z + 0.08f;
    view = tan(39.598f * 3.1415927f / 180.0f * 0.5f) * 100.0 / dist;
    cam->unk3C = view;
    cam->unk40 = view * 3.0f * 0.25f;
}
