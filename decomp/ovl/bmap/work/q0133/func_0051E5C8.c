#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; s16 fovKeyCount; u8 pad1E[2]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneS16Vec { s16 x; s16 y; s16 z; } EvtSceneS16Vec;
typedef struct EvtSceneU8Vec { u8 x; u8 y; u8 z; } EvtSceneU8Vec;
typedef struct EvtSceneModel { u8 pad0[8]; s8 unk8; u8 pad9[5]; s16 unkE; u8 pad10[4]; B3dRwMatrix *matrix; u8 pad18[0x10]; s16 anime; s16 unk2A; f32 animeTime; f32 animeEnd; f32 unk34; f32 animeSpeed; } EvtSceneModel;
typedef struct EvtSceneParticle { B3dClump *clump; u8 pad4[6]; s16 unkA; s8 unkC; u8 padD[0xF]; s16 anime; s16 unk1E; f32 animeTime; f32 animeEnd; f32 unk28; f32 animeSpeed; } EvtSceneParticle;
typedef struct EvtSceneB3dCamera { u8 pad0[0x11]; s8 unk11; u8 pad12[2]; B3dMatrix *matrix; u8 pad18[8]; s16 flags; s16 anime; f32 animeTime; f32 animeEnd; f32 unk2C; f32 animeSpeed; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; u8 pad44[8]; u8 fadeR; u8 fadeG; u8 fadeB; u8 pad4F; s32 unk50; f32 fogPlane; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; } EvtSceneB3dCamera;
typedef struct EvtSceneB3dLight { u8 pad0[8]; s8 unk8; u8 unk9; s16 unkA; f32 unkC; f32 unk10; B3dMatrix *matrix; u8 r; u8 g; u8 b; u8 a; void (*func)(); s32 unk20; s32 unk24; } EvtSceneB3dLight;
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern s32 D_005A62D0[];
extern s8 D_005A6348;
extern s32 D_005A6350[];
extern s8 D_005A6364;
extern s32 D_005A6368[];
extern s8 D_005A63B8;
extern s8 D_005A63E0[5];
extern EvtSceneS16Vec D_005A63E8[5];
extern u16 D_005A6408[5];
extern u16 D_005A6418[5];
extern EvtSceneU8Vec D_005A6428[5];
extern EvtSceneS16Vec D_005A6438[5];
extern f32 D_005A6B64;
extern f32 D_005A6B68;
extern u16 D_005A6B70;
extern u8 D_005A6B72;
extern s32 D_005A6B78[];
extern s32 D_005A6BA0;
/* code */
/* Per-frame event scene update: syncs effect frames, animation time of models/particles/camera, the field-of-view interpolation and the light colour fades. */
void func_0051E5C8(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneB3dCamera *camera;
    EvtSceneModel *model;
    EvtSceneParticle *particle;
    EvtSceneB3dLight *light;
    f32 time;
    s32 i;
    s32 j;
    s32 r;
    s32 g;
    s32 b;
    u16 *cur;

    for (i = 0; i < D_005A63B8; i++) {
        MEFFECT_EffectGetWork(D_005A6368[i])->unk2 = work->unk1C;
    }
    for (i = 0; i < D_005A6BA0; i++) {
        MEFFECT_EffectGetWork(D_005A6B78[i])->unk6 = work->unk1C;
    }

    time = (f32)((u16)work->unk1C * SYS_GetVsyncVal()) / 60.0f;
    camera = (EvtSceneB3dCamera *)B3D_GetCamera(3);
    camera->unk2C = time;
    if (D_005A6B72 != 0) {
        if (--D_005A6B70 == 0) {
            D_005A6B72 = 0;
        }
        D_005A6B68 += D_005A6B64 / 100.0f;
        B3D_AngleToViewWindow(&camera->viewX, &camera->viewY, D_005A6B68, 4.0f / 3.0f);
    }

    for (i = 0; i < D_005A6348; i++) {
        model = (EvtSceneModel *)B3D_GetModel(D_005A62D0[i]);
        if (model->anime >= 0 && (model->unkE & 2)) {
            model->unk34 = time;
        }
    }
    for (i = 0; i < D_005A6364; i++) {
        particle = (EvtSceneParticle *)B3D_GetParticle(D_005A6350[i]);
        if (particle->anime >= 0) {
            particle->unk28 = time;
        }
    }

    for (i = 0; i < 5; i++) {
        if (D_005A63E0[i] == -1) {
            continue;
        }
        light = (EvtSceneB3dLight *)B3D_GetLight(D_005A63E0[i]);
        j = i * 3;
        if (D_005A6418[i] != 0) {
            cur = &((u16 *)D_005A6438)[j];
            light->r = cur[0] / 100;
            light->g = cur[1] / 100;
            light->b = cur[2] / 100;
            D_005A6418[i] = 0;
        } else if (D_005A6408[i] == 0) {
            r = j;
            g = j + 1;
            b = j + 2;
            light->r = ((u8 *)D_005A6428)[r];
            light->g = ((u8 *)D_005A6428)[g];
            light->b = ((u8 *)D_005A6428)[b];
            D_005A63E0[i] = -1;
        } else {
            r = j;
            g = j + 1;
            b = j + 2;
            ((u16 *)D_005A6438)[r] += ((u16 *)D_005A63E8)[r];
            ((u16 *)D_005A6438)[g] += ((u16 *)D_005A63E8)[g];
            ((u16 *)D_005A6438)[b] += ((u16 *)D_005A63E8)[b];
            light->r = ((u16 *)D_005A6438)[r] / 100;
            light->g = ((u16 *)D_005A6438)[g] / 100;
            light->b = ((u16 *)D_005A6438)[b] / 100;
            D_005A6408[i]--;
        }
    }
}
