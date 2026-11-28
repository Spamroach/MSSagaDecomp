#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapHitFace { u8 type; u8 pad1; u16 zokusei; s16 xMin; s16 zMin; s16 xMax; s16 zMax; f32 vtx[7]; f32 plane[4]; } FmapHitFace;
typedef struct FmapHitBlock { u8 pad0[8]; s32 next; u8 pad0C[4]; u16 cond[4]; f32 yMax; f32 yMin; f32 x; f32 z; f32 w; f32 d; u8 pad30[0xC]; u16 faceNum; u8 pad3E[2]; FmapHitFace face[1]; } FmapHitBlock;
typedef struct FmapPoint { u16 type; u8 pad2[4]; u16 id; u8 pad8[0x10]; f32 pos[3]; } FmapPoint;
typedef struct FmapPointBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 pointNum; u8 pad32[2]; FmapPoint point[1]; } FmapPointBlock;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern FmapHitBlock *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
/* code */
/* Finds the save point of the current map and returns its position (1 = found). */
s32 FMAP_GetSavePointPosition(s16 id, f32 *x, f32 *y, f32 *z)
{
    FmapMapData *map;
    FmapPointBlock *block;
    FmapPoint *point;
    s32 handle;
    s16 i;
    s32 type;
    register s32 limit __asm__("$22") = 3;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);

    for (handle = map->unk88; !func_00534038(handle); handle = func_00534040(handle)) {
        block = (FmapPointBlock *)func_00533FF8(handle);
        func_00532248(block->cond);
        point = block->point;
        for (i = 0; i < block->pointNum; i++) {
            __asm__ ("" : : "r"(limit));
            type = point->type;
            if (type >= 0) {
                if (type < 3 && (u32)(point->id - 0xA8C) < 0x4E) {
                    *x = point->pos[0];
                    *y = point->pos[1];
                    *z = point->pos[2];
                    return 1;
                }
            }
        }
        {
            register s32 pointType = point->type;
            register s32 supported __asm__("$2");
            /* The retail loop repeats this type check before advancing the block handle. */
            __asm__ volatile (
                ".set push\n\t"
                ".set noreorder\n\t"
                "bgezl %1, 1f\n\t"
                "slti %0, %1, 3\n"
                "1:\n\t"
                ".set pop"
                : "=&r"(supported) : "r"(pointType));
        }
    }
    return 0;
}
