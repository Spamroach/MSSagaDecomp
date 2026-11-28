#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; s8 unk11; u8 pad12[0x6E]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B; s16 cellW; s16 cellH; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern void func_0052F780(s16 objNo, s32 arg1);
extern f32 D_00630BE0;
extern f32 D_00630BE4;
extern s16 FMAP_glb_MapBuff[4];
/* code */
/* Finds the 2x2 map blocks around the player (wrapping at the map edge), unloads the buffered blocks no
 * longer needed and loads the missing ones into free buffer slots. */
void func_0052FDC8(s16 mapNo)
{
    FmapMapData *map;
    f32 baseX;
    f32 baseZ;
    f32 x;
    f32 z;
    s16 nearId[4];
    s16 id;
    s16 i;
    s16 j;
    s16 emptyId;

    baseX = FMAP_glb_player.pos[0];
    baseZ = FMAP_glb_player.pos[2] - 100.0f;
    map = FMAP_maddress(mapNo);
    if (map->unk11 != 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            x = baseX - (f32)((map->cellW - 100) / 2) + (f32)((map->cellW - 100) * j);
            z = baseZ - (f32)((map->cellH - 100) / 2) + (f32)((map->cellH - 100) * i);
            while (x > D_00630BE0) {
                x -= D_00630BE0;
            }
            while (x < 0.0f) {
                x += D_00630BE0;
            }
            while (z > D_00630BE4) {
                z -= D_00630BE4;
            }
            while (z < 0.0f) {
                z += D_00630BE4;
            }
            if (x >= 0.0f && x < (f32)(map->cellW * map->width) && z >= 0.0f && z < (f32)(map->cellH * map->height)) {
                id = map->grid[(s16)(z / map->cellH) * map->width + (s16)(x / map->cellW)];
            } else {
                id = -1;
            }
            nearId[i * 2 + j] = id;
        }
    }
    emptyId = -1;   /* kept in its own register by the original code */
    for (i = 0; i < 4; i++) {
        id = FMAP_glb_MapBuff[i];
        if (id != emptyId) {
            for (j = 0; j < 4; j++) {
                if (nearId[j] == id) {
                    break;
                }
            }
            if (j >= 4) {
                func_0052F780(i + 2, -1);
                FMAP_glb_MapBuff[i] = -1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        id = nearId[i];
        if (id == -1) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (FMAP_glb_MapBuff[j] == id) {
                break;
            }
        }
        if (j < 4) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (FMAP_glb_MapBuff[j] == -1) {
                FMAP_glb_MapBuff[j] = id;
                func_0052F780(j + 2, id + 0x43CB);
                break;
            }
        }
    }
}
