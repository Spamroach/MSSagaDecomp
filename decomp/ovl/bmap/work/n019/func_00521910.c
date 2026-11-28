#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMapObj { u16 type; u16 cond; u8 pad4[8]; f32 radius; u8 pad10[8]; f32 x; f32 y; f32 z; u8 pad24[0xC]; f32 offX; f32 offY; f32 offZ; u8 pad3C[0x70]; } FmapMapObj;
typedef struct FmapMapObjBlock { u8 pad0[0x10]; u16 cond[0x10]; s16 objNum; u8 pad32[2]; FmapMapObj obj[1]; } FmapMapObjBlock;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
extern FmapMapObjBlock *func_00533FF8(s32 handle);
/* code */
/* Returns 1 when a circle of obj's radius at (x, y, z) touches another active solid object of the current map. */
s32 func_00521910(FmapMapObj *self, f32 x, f32 y, f32 z)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMapObjBlock *block;
    FmapMapObj *obj;
    s32 handle;
    s16 i;
    f32 radius;
    f32 tolerance;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 objY;

    if (self != NULL) {
        switch (self->type) {
        case 0:
        case 1:
        case 2:
            radius = self->radius;
            break;
        }
    } else {
        radius = 0.0f;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00534038(work->unk68)) {
        return 0;
    }
    map = FMAP_maddress(work->unk68);
    for (handle = map->unk88; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        if (!func_00532248(block->cond)) {
            continue;
        }
        obj = block->obj;
        for (i = 0; i < block->objNum; i++) {
            switch (obj->type) {
            case 0:
            case 1:
                if (func_00532248(&obj->cond) && (self == NULL || obj != self) && obj->radius > 0.0) {
                    objY = obj->y;
                    tolerance = 5.0f;
                    if (map->type == 1) {
                        tolerance = 1.0f;
                    }
                    if (!(objY < y - tolerance) && !(y + tolerance < objY)) {
                        dx = obj->x + obj->offX - x;
                        dz = obj->z + obj->offZ - z;
                        dist = obj->radius + radius;
                        if (dx * dx + dz * dz <= dist * dist) {
                            return 1;
                        }
                    }
                }
                break;
            case 2:
                break;
            }
            switch (obj->type) {
            case 0:
            case 1:
            case 2:
                obj = (FmapMapObj *)((u8 *)obj + 0xAC);
                break;
            case 3:
                obj = (FmapMapObj *)((u8 *)obj + 8);
                break;
            }
        }
    }
    return 0;
}
