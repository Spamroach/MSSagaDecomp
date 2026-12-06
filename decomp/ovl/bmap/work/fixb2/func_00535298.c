#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0xC]; s32 dataSize; s8 type; s8 unk11; u8 pad12; s8 camArea; f32 camOfs[3]; f32 camFov; f32 camNear; f32 camFar; f32 camRotA[4]; f32 camRotB[4]; f32 camDirB[2]; f32 camDirA[2]; f32 camDirMid[2]; f32 quat[4]; f32 unk74; f32 unk78; u8 pad7C[4]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 unk90; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B; s16 cellW; s16 cellH; s16 width; s16 height; s16 unkA4; s16 unkA6; s16 grid[1]; } FmapMapData;
/* code */
/* Sets the map camera's view window from its fov, zooming in as the distance between from and to grows past unk74. */
s32 func_00535298(f32 from[4], f32 to[4])
{
    FmapTaskWork *work;
    FmapMapData *map;
    B3dCamera *camera;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist2;
    f32 view;
    f32 zoom;
    f32 base;
    f32 near;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work->flags & 8) {
        return 0;
    }
    map = FMAP_maddress(work->unk68);
    camera = (B3dCamera *)B3D_GetCamera(work->camera[0]);
    dx = to[0] - from[0];
    dy = to[1] - from[1];
    dz = to[2] - from[2];
    if (map->unk74 == 0.0) {
        base = tan(map->camFov * 3.1415927f / 180.0f * 0.5f);
        camera->unk3C = base;
        camera->unk40 = base * 0.75f;
        return 0;
    }
    switch (map->type) {
    case 0:
    case 2:
        if (map->unk74 == -1.0f) {
            map->unk74 = 100.0f;
        }
        if (map->unk78 == -1.0f) {
            map->unk78 = 50.0f;
        }
        break;
    case 1:
        if (map->unk74 == -1.0f) {
            map->unk74 = 10.0f;
        }
        if (map->unk78 == -1.0f) {
            map->unk78 = 50.0f;
        }
        break;
    }
    dist2 = dx * dx + dy * dy + dz * dz;
    view = tan(map->camFov * 3.1415927f / 180.0f * 0.5f);
    if (dist2 < map->unk74 * map->unk74) {
        camera->unk3C = view;
        camera->unk40 = view * 0.75f;
        return 0;
    }
    near = (sqrt(dist2) - map->unk74) * (100.0 - map->unk78) / 100.0 + map->unk74;
    zoom = view * map->unk74 / near;
    camera->unk3C = zoom;
    camera->unk40 = zoom * 0.75f;
    return 1;
}
