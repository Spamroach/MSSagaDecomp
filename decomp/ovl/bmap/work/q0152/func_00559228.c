#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptEffectPoint { s16 node; s8 unk2; s8 kind; B3dV3d pos; s32 *unk10; void *unk14; } CptEffectPoint;
extern void func_00559228(s32 model);
/* code */
/* Plays the keyframe animation of cockpit model `model`: per track, interpolates node scale (y or z), texture UV scroll or material alpha between two keys of a 120-frame loop. */
void func_00559228(s32 model)
{
    EvtSceneCockpit *anim;
    CptEffectPoint *track;
    B3dV3d scale;
    B3dAlignedMatrix mtx;
    B3dV3d *axis;
    s32 i;
    s32 frame;
    s32 key;
    s32 prev;
    s32 range;
    s32 alpha;
    s32 step;
    f32 elapsed;
    f32 delta;
    f32 now;

    /* Shared struct fields: work->unk4 = current frame; point.unk2 = index of the next key, point.unk10 = key frame numbers, point.unk14 = key values (s32 or f32 by kind), point.pos = rest axis / last UV offset. */
    anim = NULL;
    for (i = 0; i < 6; i++) {
        if (model == D_0063E250[i].unk0) {
            anim = (EvtSceneCockpit *)D_0063E250[i].unk4;
            break;
        }
    }
    if (anim == NULL) {
        return;
    }
    for (i = 0; i < 20 && (track = &anim->point[i])->node != -1; i++) {
        frame = anim->unk4;
        if (frame == track->unk10[track->unk2]) {
            if (frame == 120) {
                track->unk2 = 1;
                frame = 0;
            } else {
                track->unk2++;
            }
        }
        key = track->unk2;
        prev = key - 1;
        switch (track->kind) {
        case 0:
            range = ((s32 *)track->unk14)[key] - ((s32 *)track->unk14)[prev];
            scale.y = (f32)(((s32 *)track->unk14)[prev] + range * (frame - track->unk10[prev]) / (track->unk10[key] - track->unk10[prev])) / 100.0f;
            scale.x = 1.0f;
            scale.z = 1.0f;
            B3D_ModelGetMatrix(anim->model, track->node, &mtx);
            axis = &mtx.m.up;
            axis->x = track->pos.x;
            axis->y = track->pos.y;
            axis->z = track->pos.z;
            B3D_ScaleObject((B3dMatrix *)&mtx, &scale, 0);
            B3D_ModelSetMatrix(anim->model, track->node, &mtx);
            break;
        case 1:
            range = ((s32 *)track->unk14)[key] - ((s32 *)track->unk14)[prev];
            scale.z = (f32)(((s32 *)track->unk14)[prev] + range * (frame - track->unk10[prev]) / (track->unk10[key] - track->unk10[prev]));
            B3D_GetModel(anim->model);
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z /= 100.0f;
            B3D_ModelGetMatrix(anim->model, track->node, &mtx);
            axis = &mtx.m.at;
            axis->x = track->pos.x;
            axis->y = track->pos.y;
            axis->z = track->pos.z;
            B3D_ScaleObject((B3dMatrix *)&mtx, &scale, 0);
            B3D_ModelSetMatrix(anim->model, track->node, &mtx);
            break;
        case 2:
            elapsed = (f32)(frame - track->unk10[prev]);
            now = ((f32 *)track->unk14)[prev] + (((f32 *)track->unk14)[key] - ((f32 *)track->unk14)[prev]) * elapsed / (f32)(track->unk10[key] - track->unk10[prev]);
            delta = now - track->pos.x;
            track->pos.x = now;
            B3D_TransformGeometryTextureUV(anim->model, track->node, delta, 0.0f);
            break;
        case 3:
            elapsed = (f32)(frame - track->unk10[prev]);
            now = ((f32 *)track->unk14)[prev] + (((f32 *)track->unk14)[key] - ((f32 *)track->unk14)[prev]) * elapsed / (f32)(track->unk10[key] - track->unk10[prev]);
            delta = now - track->pos.x;
            track->pos.x = now;
            B3D_TransformGeometryTextureUV(anim->model, track->node, 0.0f, delta);
            break;
        case 4:
            step = (((s32 *)track->unk14)[key] - ((s32 *)track->unk14)[prev]) * (frame - track->unk10[prev]) / (track->unk10[key] - track->unk10[prev]);
            alpha = ((s32 *)track->unk14)[prev] + step;
            B3D_ModelSetMaterialAlpha(alpha, anim->model, track->node);
            break;
        case 5:
            delta = track->pos.x;
            track->pos.x = ((f32 *)track->unk14)[prev];
            delta = track->pos.x - delta;
            B3D_TransformGeometryTextureUV(anim->model, track->node, delta, 0.0f);
            break;
        }
    }
    if (D_00596BF0 != 1) {
        if (anim->unk4 == 120) {
            anim->unk4 = 0;
        }
        anim->unk4++;
    }
}
