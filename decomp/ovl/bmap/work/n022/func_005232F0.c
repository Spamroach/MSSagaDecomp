#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x73]; s32 hitList; s32 pointList; u8 pad8C[4]; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapHitFace { u8 type; u8 unk1; u16 zokusei; s16 xMin; s16 zMin; s16 xMax; s16 zMax; f32 vtx[7]; f32 plane[4]; } FmapHitFace;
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
            if (face->unk1 != 0) {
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
