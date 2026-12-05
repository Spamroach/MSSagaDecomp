#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapHitFace { u8 type; u8 kind; u16 zokusei; s16 xMin; s16 zMin; s16 xMax; s16 zMax; f32 vtx[7]; f32 plane[4]; } FmapHitFace;
typedef struct FmapHitBlock { u8 pad0[8]; s32 next; u8 pad0C[4]; u16 cond[4]; f32 yMax; f32 yMin; f32 x; f32 z; f32 w; f32 d; u8 pad30[0xC]; u16 faceNum; u8 pad3E[2]; FmapHitFace face[1]; } FmapHitBlock;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern FmapHitBlock *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
extern f32 func_00521B50(f32 *pos, FmapHitFace *face);
extern s32 func_00521B88(f32 *pos, FmapHitFace *face);
extern s32 func_00521910(void *obj, f32 x, f32 y, f32 z);
extern f32 D_00630BE0;
extern f32 D_00630BE4;
/* code */
/* Finds the ground height under a position from the map's collision polygons; returns whether ground was found. */
s32 func_00521C80(f32 *in, void *obj, f32 *outY, u8 flags)
{
    f32 pos[3];
    FmapMapData *map;
    FmapHitBlock *block;
    FmapHitFace *face;
    s32 handle;
    s32 i;
    s32 found;
    s32 result;
    s16 ix;
    s16 iz;
    f32 h;
    f32 best;
    FmapTaskWork *work;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    pos[0] = in[0];
    pos[1] = in[1];
    pos[2] = in[2];
    if (map->type == 0) {
        while (D_00630BE0 < pos[0]) {
            pos[0] -= D_00630BE0;
        }
        while (pos[0] < 0.0) {
            pos[0] += D_00630BE0;
        }
        while (pos[2] > D_00630BE4) {
            pos[2] -= D_00630BE4;
        }
        while (pos[2] < 0.0) {
            pos[2] += D_00630BE4;
        }
    }
    if (outY != NULL) {
        *outY = pos[1];
    }
    result = 0;
    best = -999999.0f;
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00534038(work->unk68) == 0) {
        if (flags & 2) {
            found = 1;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_00534038(handle) == 0; handle = func_00534040(handle)) {
                block = func_00533FF8(handle);
                if (func_00532248(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->kind == 0) {
                        switch (face->type) {
                        case 1:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_00521B88(pos, face)) {
                                h = func_00521B50(pos, face);
                                if (h - pos[1] <= 2.0 && best < h) {
                                    best = h;
                                }
                            }
                            break;
                        case 2:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_00521B88(pos, face)) {
                                h = func_00521B50(pos, face);
                                if (h - pos[1] <= 2.0 && h - pos[1] >= -2.0 && !(h - pos[1] < best)) {
                                    found = 0;
                                }
                            }
                            break;
                        }
                        if (!found) break;
                    }
                }
                if (!found) break;
            }
            if (found && best != -999999.0f) {
                result = 1;
            }
        }
        if (flags & 4) {
            found = 1;
            work = (FmapTaskWork *)FMAP_glb_task_info->state;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_00534038(handle) == 0; handle = func_00534040(handle)) {
                block = func_00533FF8(handle);
                if (func_00532248(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->kind == 2) {
                        switch (face->type) {
                        case 1:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_00521B88(pos, face)) {
                                h = func_00521B50(pos, face);
                                if (best < h) {
                                    best = h;
                                }
                            }
                            break;
                        case 2:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_00521B88(pos, face)) {
                                func_00521B50(pos, face);
                                found = 0;
                            }
                            break;
                        }
                        if (!found) break;
                    }
                }
                if (!found) break;
            }
            if (found && best != -999999.0f) {
                result = 1;
            }
        }
        if (flags & 8) {
            work = (FmapTaskWork *)FMAP_glb_task_info->state;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_00534038(handle) == 0; handle = func_00534040(handle)) {
                block = func_00533FF8(handle);
                if (func_00532248(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->kind == 1 && ix >= face->xMin && ix <= face->xMax && iz >= face->zMin
                        && iz <= face->zMax && func_00521B88(pos, face)) {
                        h = func_00521B50(pos, face);
                        if (best < h) {
                            best = h;
                        }
                    }
                }
            }
            if (best != -999999.0f) {
                result = 1;
            }
        }
        if ((flags & 0xE) == 0) {
            result = 1;
            work = (FmapTaskWork *)FMAP_glb_task_info->state;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_00534038(handle) == 0; handle = func_00534040(handle)) {
                block = func_00533FF8(handle);
                if (func_00532248(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->type == 1 && ix >= face->xMin && ix <= face->xMax && iz >= face->zMin
                        && iz <= face->zMax && func_00521B88(pos, face)) {
                        h = func_00521B50(pos, face);
                        if (h - pos[1] <= 2.0 && best < h) {
                            best = h;
                        }
                    }
                }
            }
        }
    }
    if (best == -999999.0f) {
        best = pos[1];
    }
    if (flags & 1) {
        if (func_00521910(obj, pos[0], best, pos[2])) {
            result = 0;
        }
    }
    if (outY != NULL) {
        *outY = best;
    }
    return result;
}
