#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0xC]; s32 dataSize; s8 type; s8 unk11; u8 pad12; s8 camArea; f32 camOfs[3]; f32 camFov; f32 camNear; f32 camFar; f32 camRotA[4]; f32 camRotB[4]; f32 camDirB[2]; f32 camDirA[2]; f32 camDirMid[2]; f32 quat[4]; f32 unk74; f32 unk78; u8 pad7C[4]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 unk90; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B; s16 cellW; s16 cellH; s16 width; s16 height; s16 unkA4; s16 unkA6; s16 grid[1]; } FmapMapData;
/* code */
/* Sets up the map's camera limit directions (XZ) from its two rotations; camRotA[3] == 3 means no limit. */
void func_00534E18(void)
{
    FmapTaskWork *work;
    FmapMapData *map;
    f32 vec[4];
    f32 rot[4];

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    if (map->camRotA[3] == 3.0f) {
        map->camArea = 3;
        return;
    }
    rot[0] = map->camRotA[0];
    rot[1] = map->camRotA[1];
    rot[2] = map->camRotA[2];
    rot[3] = map->camRotA[3];
    func_0051F2F0(vec, rot);
    vec[1] = 0.0f;
    sceVu0Normalize(vec, vec);
    map->camDirA[0] = vec[0];
    map->camDirA[1] = vec[2];
    rot[0] = map->camRotB[0];
    rot[1] = map->camRotB[1];
    rot[2] = map->camRotB[2];
    rot[3] = map->camRotB[3];
    func_0051F2F0(vec, rot);
    vec[1] = 0.0f;
    sceVu0Normalize(vec, vec);
    map->camDirB[0] = vec[0];
    map->camDirB[1] = vec[2];
    vec[0] = map->camDirA[1] - map->camDirB[1];
    vec[1] = 0.0f;
    vec[2] = -map->camDirA[0] + map->camDirB[0];
    vec[3] = 1.0f;
    sceVu0Normalize(vec, vec);
    map->camDirMid[0] = vec[0];
    map->camDirMid[1] = vec[2];
    if (-map->camDirA[1] * map->camDirB[0] + map->camDirA[0] * map->camDirB[1] > 0.0f) {
        map->camArea = 0;
    } else {
        map->camArea = 1;
    }
}
