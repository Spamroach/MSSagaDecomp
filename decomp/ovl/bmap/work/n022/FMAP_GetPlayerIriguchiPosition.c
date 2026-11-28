#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x73]; s32 hitList; s32 pointList; u8 pad8C[4]; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMapObj { s16 id; u16 flags; f32 pos[3]; u8 pad10[0x10]; } FmapMapObj;
extern FmapMapData *FMAP_maddress(s16 mapNo);
/* code */
/* Looks up the entrance with the given id in the current map and returns its position (1 = found). */
s32 FMAP_GetPlayerIriguchiPosition(s16 id, f32 *x, f32 *y, f32 *z)
{
    FmapMapData *map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    FmapMapObj *obj = (FmapMapObj *)(((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC);
    s16 i;

    for (i = 0; i < map->objNum; i++, obj++) {
        if (obj->id != id || (obj->flags & 2)) {
            continue;
        }
        if (x != NULL) {
            *x = obj->pos[0];
        }
        if (y != NULL) {
            *y = obj->pos[1];
        }
        if (z != NULL) {
            *z = obj->pos[2];
        }
        return 1;
    }
    return 0;
}
