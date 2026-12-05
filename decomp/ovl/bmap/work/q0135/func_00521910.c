#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 when a circle of obj's radius at (x, y, z) touches another active solid object of the current map. */
s32 func_00521910(void *selfObj, f32 x, f32 y, f32 z)
{
    FmapNpcEntry *self = selfObj;
    FmapTaskWork *work;
    FmapMapData *map;
    FmapNpcBlock *block;
    FmapNpcEntry *obj;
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
            radius = self->unkC;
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
        obj = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (obj->type) {
            case 0:
            case 1:
                if (func_00532248(&obj->cond) && (self == NULL || obj != self) && obj->unkC > 0.0) {
                    objY = obj->pos[1];
                    tolerance = 5.0f;
                    if (map->type == 1) {
                        tolerance = 1.0f;
                    }
                    if (!(objY < y - tolerance) && !(y + tolerance < objY)) {
                        dx = obj->pos[0] + obj->ofs[0] - x;
                        dz = obj->pos[2] + obj->ofs[2] - z;
                        dist = obj->unkC + radius;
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
                obj = (FmapNpcEntry *)((u8 *)obj + 0xAC);
                break;
            case 3:
                obj = (FmapNpcEntry *)((u8 *)obj + 8);
                break;
            }
        }
    }
    return 0;
}
