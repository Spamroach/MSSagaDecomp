#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapHitBlock { u8 pad0[8]; s32 next; u8 pad0C[4]; u16 cond[4]; f32 yMax; f32 yMin; f32 x; f32 z; f32 w; f32 d; u8 pad30[0xC]; u16 faceNum; u8 pad3E[2]; FmapHitFace face[1]; } FmapHitBlock;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern FmapHitBlock *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
extern f32 func_00521B50(f32 *pos, FmapHitFace *face);
extern s32 func_00521B88(f32 *pos, FmapHitFace *face);
/* code */
/* Returns the highest floor face under pos (at most 2 above it) and its height, NULL when none. */
FmapHitFace *func_005232F0(f32 *pos, f32 *outHeight)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapHitBlock *block;
    FmapHitFace *face;
    s32 handle;
    s32 i;
    s16 ix;
    s16 iz;
    f32 height;
    f32 best;
    FmapHitFace *found;

    if (func_00534038(work->unk68)) {
        return NULL;
    }
    best = -999999.0f;
    found = NULL;
    handle = FMAP_maddress(work->unk68)->hitList;
    ix = (s32)pos[0];
    iz = (s32)pos[2];
    for (; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        if (func_00532248(block->cond) == 0) {
            continue;
        }
        if (block->x > pos[0] || block->x + block->w < pos[0]) {
            continue;
        }
        if (block->z > pos[2] || block->z + block->d < pos[2]) {
            continue;
        }
        if (block->yMax < pos[1] || pos[1] < block->yMin) {
            continue;
        }
        for (i = 0; i < block->faceNum; i++) {
            face = &block->face[i];
            if (face->kind != 0) {
                continue;
            }
            if (face->type != 1) {
                continue;
            }
            if (ix < face->xMin || face->xMax < ix || iz < face->zMin || face->zMax < iz) {
                continue;
            }
            if (func_00521B88(pos, face) == 0) {
                continue;
            }
            height = func_00521B50(pos, face);
            if (height - pos[1] <= 2.0 && best < height) {
                found = face;
                best = height;
            }
        }
    }
    if (outHeight != NULL) {
        *outHeight = best;
    }
    return found;
}
