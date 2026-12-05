#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern FmapPlayerWork FMAP_glb_player;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 mapNo);
extern FmapHitBlock *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
extern f32 func_00521B50(f32 *pos, FmapHitFace *face);
extern s32 func_00521B88(f32 *pos, FmapHitFace *face);
extern s32 FMAP_ChkID(s16 id);
/* code */
/* Resets the field map task's pending entries and reads the special faces (kinds 4, 8, 0x20) under the player. */
void func_00523820(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapHitBlock *block;
    FmapHitFace *face;
    s32 handle;
    s32 i;
    s16 ix;
    s16 iz;
    f32 height;
    s32 id4;
    s32 id20;
    s32 id8;
    s16 *last;

    work->unk1C = -1;
    work->unk18 = 0;
    for (i = 0; i < 1; i++) {
        work->unk40[i] = -1;
        work->unk40[i + 2] = -1;
    }
    for (i = 0; i < 4; i++) {
        work->unk48[i] = -1;
    }
    if (func_00534038(work->unk68)) {
        return;
    }
    id8 = -1;
    id20 = -1;
    id4 = -1;
    handle = FMAP_maddress(work->unk68)->hitList;
    ix = (s32)FMAP_glb_player.pos[0];
    iz = (s32)FMAP_glb_player.pos[2];
    for (; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        if (func_00532248(block->cond) == 0) {
            continue;
        }
        if (block->x > FMAP_glb_player.pos[0] || block->x + block->w < FMAP_glb_player.pos[0]) {
            continue;
        }
        if (block->z > FMAP_glb_player.pos[2] || block->z + block->d < FMAP_glb_player.pos[2]) {
            continue;
        }
        if (block->yMax < FMAP_glb_player.pos[1] || FMAP_glb_player.pos[1] < block->yMin) {
            continue;
        }
        for (i = 0; i < block->faceNum; i++) {
            face = &block->face[i];
            if (ix < face->xMin || face->xMax < ix || iz < face->zMin || face->zMax < iz) {
                continue;
            }
            if (func_00521B88(FMAP_glb_player.pos, face) == 0) {
                continue;
            }
            height = func_00521B50(FMAP_glb_player.pos, face);
            if (height - FMAP_glb_player.pos[1] > 2.0) {
                continue;
            }
            if (height - FMAP_glb_player.pos[1] < -2.0) {
                continue;
            }
            switch (face->type) {
            case 4:
                id4 = (s16)face->zokusei;
                break;
            case 0x20:
                id20 = (s16)face->zokusei;
                break;
            case 8:
                id8 = (s16)face->zokusei;
                break;
            case 0x10:
                break;
            }
        }
    }
    work->unk98 = id4;
    if (id20 != -1) {
        work->unk90 = id20;
        work->unk94 = FMAP_glb_player.rot[1];
    } else if (FMAP_ChkID(FMAP_glb_player.unk6) == 2) {
        work->unk90 = FMAP_glb_player.unk6;
        work->unk94 = FMAP_glb_player.rot[1];
    } else {
        work->unk90 = id20;
        work->unk94 = -4.0f;
    }
    work->unk8C = id8;
    last = work->unk9A;
    for (i = 0; i < 1; i++) {
        last[i] = -1;
    }
    last[1] = -1;
}
