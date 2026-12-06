#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0xC]; s32 dataSize; s8 type; s8 unk11; u8 pad12; s8 camArea; f32 camOfs[3]; f32 camFov; f32 camNear; f32 camFar; f32 camRotA[4]; f32 camRotB[4]; f32 camDirB[2]; f32 camDirA[2]; f32 camDirMid[2]; f32 quat[4]; f32 unk74; f32 unk78; u8 pad7C[4]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 unk90; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B; s16 cellW; s16 cellH; s16 width; s16 height; s16 unkA4; s16 unkA6; s16 grid[1]; } FmapMapData;
/* code */
/* Clamps pos (seen from center) into the map's camera area; returns 1 when it had to be moved onto a limit line. */
s32 func_00535010(f32 out[4], f32 center[4], f32 pos[4])
{
    FmapTaskWork *work;
    FmapMapData *map;
    f32 axis[4];
    f32 vec[4];
    f32 dx;
    f32 dz;
    s32 side;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    if (map->camArea == 3) {
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        return 0;
    }
    dx = pos[0] - center[0];
    dz = pos[2] - center[2];
    side = 0;
    if (dx * -map->camDirA[1] + dz * map->camDirA[0] < 0.0f) {
        side = 1;
    }
    if (dx * map->camDirB[1] + dz * -map->camDirB[0] < 0.0f) {
        side |= 2;
    }
    if (side == 0) {
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        return 0;
    }
    if (map->camArea == 0) {
        switch (side & 3) {
        case 1:
            axis[0] = map->camDirA[0];
            axis[1] = 0.0f;
            axis[2] = map->camDirA[1];
            axis[3] = 1.0f;
            break;
        case 2:
            axis[0] = map->camDirB[0];
            axis[1] = 0.0f;
            axis[2] = map->camDirB[1];
            axis[3] = 1.0f;
            break;
        case 3:
            if (dx * map->camDirMid[1] + dz * -map->camDirMid[0] < 0.0f) {
                axis[0] = map->camDirA[0];
                axis[1] = 0.0f;
                axis[2] = map->camDirA[1];
                axis[3] = 1.0f;
            } else {
                axis[0] = map->camDirB[0];
                axis[1] = 0.0f;
                axis[2] = map->camDirB[1];
                axis[3] = 1.0f;
            }
            break;
        }
    } else {
        switch (side & 3) {
        case 1:
        case 2:
            out[0] = pos[0];
            out[1] = pos[1];
            out[2] = pos[2];
            out[3] = 1.0f;
            return 0;
        case 3:
            if (dx * map->camDirMid[1] + dz * -map->camDirMid[0] < 0.0f) {
                axis[0] = map->camDirA[0];
                axis[1] = 0.0f;
                axis[2] = map->camDirA[1];
                axis[3] = 1.0f;
            } else {
                axis[0] = map->camDirB[0];
                axis[1] = 0.0f;
                axis[2] = map->camDirB[1];
                axis[3] = 1.0f;
            }
            break;
        }
    }
    vec[0] = dx;
    vec[1] = 0.0f;
    vec[2] = dz;
    vec[3] = 1.0f;
    func_00534F98(vec, vec, axis);
    dx = vec[0];
    dz = vec[2];
    out[0] = dx + center[0];
    out[1] = pos[1];
    out[2] = dz + center[2];
    out[3] = 1.0f;
    return 1;
}
