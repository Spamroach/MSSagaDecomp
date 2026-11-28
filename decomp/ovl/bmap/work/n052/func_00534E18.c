#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; s8 camType; u8 pad12; s8 camArea; f32 camOfs[3]; f32 camFov; f32 camNear; f32 camFar; f32 camRotA[4]; f32 camRotB[4]; f32 camDirB[2]; f32 camDirA[2]; f32 camDirMid[2]; u8 pad64[0x10]; f32 unk74; f32 unk78; u8 pad7C[4]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern void func_0051F2F0(f32 out[4], f32 q[4]);
extern void sceVu0Normalize(f32 v0[4], f32 v1[4]);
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
