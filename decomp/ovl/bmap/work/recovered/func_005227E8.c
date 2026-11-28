#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00521910(void *obj, f32 x, f32 y, f32 z);
extern s32 func_00521C80(f32 *in, void *obj, f32 *outY, u8 flags);
extern void sceVu0AddVector(f32 v0[4], f32 v1[4], f32 v2[4]);
extern f32 proj_matrix[][2];
extern f32 D_00630BE0;
extern f32 D_00630BE4;
/* code */
/* Moves pos by move against the map's ground; when blocked, finds the last free point and slides sideways (out = result, returns 1 when blocked). */
s32 func_005227E8(f32 *out, f32 *move, f32 *pos, void *obj, u8 flags, s8 retry)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapMapData *map;
    s16 lo[2];
    s16 hi[2];
    s16 state[2];
    f32 sideY[2];
    f32 mid[4];
    f32 ok[4];
    f32 ng[4];
    f32 center[4];
    f32 rot[4][4];
    f32 y;
    s16 i;
    s16 k;
    s16 angle;

    map = FMAP_maddress(work->unk68);
    if ((flags & 1) && retry == 0 && func_00521910(obj, pos[0], pos[1], pos[2])) {
        flags &= 0xFE;
    }
    ng[0] = pos[0] + move[0];
    ng[1] = pos[1] + move[1];
    ng[2] = pos[2] + move[2];
    ng[3] = 1.0f;
    if (func_00521C80(ng, obj, &y, flags)) {
        out[0] = ng[0];
        out[1] = y;
        out[2] = ng[2];
        out[3] = 1.0f;
        if (map->type == 0) {
            while (D_00630BE0 < out[0]) {
                out[0] -= D_00630BE0;
            }
            while (out[0] < 0.0) {
                out[0] += D_00630BE0;
            }
            while (D_00630BE4 < out[2]) {
                out[2] -= D_00630BE4;
            }
            while (out[2] < 0.0) {
                out[2] += D_00630BE4;
            }
        }
        return 0;
    }

    ok[0] = pos[0];
    ok[1] = pos[1];
    ok[2] = pos[2];
    ok[3] = 1.0f;
    for (i = 0; i < 4; i++) {
        mid[0] = (ok[0] + ng[0]) * 0.5f;
        mid[1] = (ok[1] + ng[1]) * 0.5f;
        mid[2] = (ok[2] + ng[2]) * 0.5f;
        mid[3] = 1.0f;
        if (func_00521C80(mid, obj, &y, flags)) {
            ok[0] = mid[0];
            ok[1] = mid[1];
            ok[2] = mid[2];
            ok[3] = 1.0f;
        } else {
            ng[0] = mid[0];
            ng[1] = mid[1];
            ng[2] = mid[2];
            ng[3] = 1.0f;
        }
    }

    ng[0] = (pos[0] + move[0] - ok[0]) * 0.5f;
    ng[1] = (pos[1] + move[1] - ok[1]) * 0.5f;
    ng[2] = (pos[2] + move[2] - ok[2]) * 0.5f;
    ng[3] = 1.0f;
    {
        register f32 endX __asm__("$f9");
        register f32 endY __asm__("$f10");
        endX = ((pos[0] + move[0]) * 0.9f);
        endY = ((pos[1] + move[1]) * 0.9f);
        center[0] = (endX + (ok[0] * 1.1f)) * 0.5f;
        center[1] = (endY + (ok[1] * 1.1f)) * 0.5f;
        center[2] = (((pos[2] + move[2]) * 0.9f) + (ok[2] * 1.1f)) * 0.5f;
    }
    center[3] = 1.0f;
    lo[0] = lo[1] = 0;
    hi[0] = hi[1] = 15;
    state[0] = state[1] = 0;
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 2; k++) {
            if (state[k] == 2) {
                continue;
            }
            angle = (lo[k] + hi[k]) / 2;
            sceVu0UnitMatrix(rot);
            if (k == 0) {
                rot[2][0] = proj_matrix[angle][1];
                rot[0][0] = proj_matrix[angle][0];
                rot[2][2] = proj_matrix[angle][0];
                rot[0][2] = -proj_matrix[angle][1];
            } else {
                rot[0][2] = proj_matrix[angle][1];
                rot[0][0] = proj_matrix[angle][0];
                rot[2][2] = proj_matrix[angle][0];
                rot[2][0] = -proj_matrix[angle][1];
            }
            sceVu0ApplyMatrix(mid, rot, ng);
            sceVu0AddVector(mid, mid, center);
            if (func_00521C80(mid, obj, &y, flags)) {
                state[k] = 1;
                hi[k] = angle;
                sideY[k] = y;
            } else {
                lo[k] = angle;
            }
        }
        if (state[0] == 1 && state[1] == 1) {
            state[1] = 0;
            state[0] = 0;
        } else {
            if (state[0] == 1) {
                state[1] = 2;
            }
            if (state[1] == 1) {
                state[0] = 2;
            }
        }
    }

    if (state[0] == 1) {
        sceVu0UnitMatrix(rot);
        rot[2][0] = proj_matrix[hi[0]][1];
        rot[0][0] = proj_matrix[hi[0]][0];
rot[2][2] = proj_matrix[hi[0]][0];
        rot[0][2] = -proj_matrix[hi[0]][1];
        sceVu0ApplyMatrix(mid, rot, ng);
        sceVu0AddVector(ok, mid, center);
        ok[1] = sideY[0];
        ok[3] = 1.0f;
    } else if (state[1] == 1) {
        sceVu0UnitMatrix(rot);
        rot[0][2] = proj_matrix[hi[1]][1];
        rot[0][0] = proj_matrix[hi[1]][0];
rot[2][2] = proj_matrix[hi[1]][0];
        rot[2][0] = -proj_matrix[hi[1]][1];
        sceVu0ApplyMatrix(mid, rot, ng);
        sceVu0AddVector(ok, mid, center);
        ok[1] = sideY[1];
        ok[3] = 1.0f;
    } else {
        ok[3] = 1.0f;
    }

    if (retry == 1 && ok[0] == pos[0] && ok[1] == pos[1] && ok[2] == pos[2]) {
        ng[0] = move[0] * 0.5f;
        ng[1] = move[1] * 0.5f;
        ng[2] = move[2] * 0.5f;
        return func_005227E8(out, move, pos, obj, 0, 0);
    }
    out[0] = ok[0];
    out[1] = ok[1];
    out[2] = ok[2];
    out[3] = ok[3];
    if (map->type == 0) {
        while (D_00630BE0 < out[0]) {
            out[0] -= D_00630BE0;
        }
        while (out[0] < 0.0) {
            out[0] += D_00630BE0;
        }
        while (D_00630BE4 < out[2]) {
            out[2] -= D_00630BE4;
        }
        while (out[2] < 0.0) {
            out[2] += D_00630BE4;
        }
    }
    return 1;
}
