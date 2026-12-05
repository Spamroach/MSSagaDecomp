/* MATCH. Two things the earlier draft missed:
 * - the quaternion copy of the +10000 (effect) case sits in a do { } while (0) (a copy macro in the original):
 *   its loop notes are scheduling barriers, which keeps the float copies and the final lui in source order.
 * - D_005A62C4 is written as ((s8 *)&D_005A62C0)[4]. With the plain symbol the function
 *   differs in 2 instructions ($t5/$s2 swapped between %hi(D_005A62C4) and %hi(D_005A6B72)): gcse numbers its
 *   hoisted %hi() pseudos in hash order of the symbol names, global-alloc breaks a priority tie by that number,
 *   and the original names are unknown. Addressing the byte from D_005A62C0 gives the order the original had.
 */
#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtSceneFile { u8 pad0[8]; s32 sceneCount; s32 sceneOffset[1]; } EvtSceneFile;
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; s16 fovKeyCount; u8 pad1E[2]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneSortEntry { s32 frame; s32 id; } EvtSceneSortEntry;
typedef struct EvtSceneObject { u16 id; s16 anime; B3dV3d pos; f32 quat[4]; } EvtSceneObject;
typedef struct EvtSceneCamera { B3dV3d pos; f32 quat[4]; f32 nearPlane; f32 farPlane; f32 angle; s16 anime; s16 pad2A; } EvtSceneCamera;
typedef struct EvtSceneFog { f32 plane; u8 r; u8 g; u8 b; u8 pad7; } EvtSceneFog;
typedef struct EvtSceneLight { u8 unk0; u8 pad1; s16 kind; s16 model; s16 unk6; u8 r; u8 g; u8 b; u8 padB[0xD]; f32 unk18; f32 unk1C; f32 unk20; f32 unk24; f32 unk28; f32 unk2C; } EvtSceneLight;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneS16Vec { s16 x; s16 y; s16 z; } EvtSceneS16Vec;
typedef struct EvtSceneU8Vec { u8 x; u8 y; u8 z; } EvtSceneU8Vec;
typedef struct EvtSceneModel { u8 pad0[8]; s8 unk8; u8 pad9[5]; s16 unkE; u8 pad10[4]; B3dRwMatrix *matrix; u8 pad18[0x10]; s16 anime; s16 unk2A; f32 animeTime; f32 animeEnd; f32 unk34; f32 animeSpeed; } EvtSceneModel;
typedef struct EvtSceneParticle { B3dClump *clump; u8 pad4[6]; s16 unkA; s8 unkC; u8 padD[0xF]; s16 anime; s16 unk1E; f32 animeTime; f32 animeEnd; f32 unk28; f32 animeSpeed; } EvtSceneParticle;
typedef struct EvtSceneB3dCamera { u8 pad0[0x11]; s8 unk11; u8 pad12[2]; B3dMatrix *matrix; u8 pad18[8]; s16 flags; s16 anime; f32 animeTime; f32 animeEnd; f32 unk2C; f32 animeSpeed; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; u8 pad44[8]; u8 fadeR; u8 fadeG; u8 fadeB; u8 pad4F; s32 unk50; f32 fogPlane; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; } EvtSceneB3dCamera;
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern void func_0051D180(Task *task);
extern void func_0051DFE8(EvtScene *scene);
extern s32 func_0051EB10(s32 code);
extern void FMAP_TaskSleepOn(void);
extern void FMAP_CameraMode(s32 mode);
extern s32 FMAP_getModelHandle(s16 id);
extern s32 FMAP_getAnimeHandle(s16 id);
extern s32 FMAP_getCokpitID(s16 id);
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern void CPT_EffectInit(s32 model, s32 cockpit, EvtSceneCockpit *work);
extern void CPT_StartEffectModelAnime(s32 anime, s32 model, EvtSceneCockpit *work);
extern Task *D_005A62C0;
extern EvtScene *D_005A62CC;
extern s32 D_005A62D0[];
extern s8 D_005A6348;
extern s32 D_005A6350[];
extern s8 D_005A6364;
extern s32 D_005A6368[];
extern s8 D_005A63B8;
extern s32 D_005A63C0[5];
extern u8 D_005A63D8[];
extern s8 D_005A63E0[5];
extern EvtSceneS16Vec D_005A63E8[5];
extern s16 D_005A6408[5];
extern s16 D_005A6418[5];
extern EvtSceneU8Vec D_005A6428[5];
extern EvtSceneS16Vec D_005A6438[5];
extern s32 D_005A6458[];
extern u8 D_005A6460;
extern EvtSceneCockpit D_005A6468[];
extern EvtSceneSortEntry D_005A6A20[];
extern u8 D_005A6B60;
extern u8 D_005A6B72;
extern s32 D_005A6B78[];
extern s32 D_005A6BA0;
extern s32 D_005A6BA4;
extern s32 D_005A6BA8;
extern u8 D_00586758[];
extern u8 D_00586760[];
extern f32 D_00586768[];
/* code */
/* Starts event scene `id`: finds it in the scene file, registers the scene task and sets up its models, effects, camera, fog and lights. */
s32 EvtScene_Init(s16 id)
{
    B3dV3d pos;
    EvtSceneFile *file;
    EvtScene *scene;
    EvtSceneWork *work;
    EvtSceneObject *obj;
    EvtSceneCamera *camData;
    EvtSceneFog *fog;
    EvtSceneLight *lightData;
    EvtSceneCommand *cmd;
    EvtSceneSortSrc *src;
    EvtSceneModel *model;
    EvtSceneParticle *particle;
    EvtSceneB3dCamera *camera;
    EvtSceneB3dLight *light;
    B3dFrame *frame;
    s32 found;
    s32 i;
    s32 j;
    u16 commandCount;
    s32 anime;
    s32 tmp[2];
    s32 k;
    s32 *sceneOffset;
    s32 *sceneCount;

    /* look the scene up in the scene file */
    file = (EvtSceneFile *)D_005A62C8;
    found = 0;
    sceneCount = &file->sceneCount;
    sceneOffset = file->sceneOffset;
    for (i = 0; i < *sceneCount; i++, sceneOffset++) {
        scene = (EvtScene *)(D_005A62C8 + *sceneOffset);
        if (scene->id == id) {
            found = 1;
            D_005A62CC = scene;
            break;
        }
    }
    if (!found) {
        for (;;) {
        }
    }

    D_005A62C0 = SYS_RgstTask(func_0051D180, sizeof(EvtSceneWork), 0xFF);
    work = (EvtSceneWork *)D_005A62C0->state;
    work->command = (EvtSceneCommand *)((u8 *)D_005A62CC + scene->commandOffset);
    work->unk4 = (u8 *)D_005A62CC + scene->unk44;
    work->unk8 = (u8 *)D_005A62CC + scene->unk38;
    work->sortSrc = (EvtSceneSortSrc *)((u8 *)D_005A62CC + scene->sortOffset);
    work->unk10 = (u8 *)D_005A62CC + scene->unk34;
    work->unk14 = (u8 *)D_005A62CC + scene->unk30;
    work->unk18 = (u8 *)D_005A62CC + scene->unk4C;
    work->unk1E = 0;
    work->unk1F = 0;
    work->unk20 = 0;
    work->unk21 = 0;
    work->unk22 = 0;
    work->unk23 = 0;
    work->unk24 = 0;
    work->unk1C = 0;
    work->unk25 = 0;
    work->unk26 = 0;
    work->unk27 = 0;

    /* clear the light handles and the light/fade state */
    for (i = 4; i >= 0; i--) {
        D_005A63C0[i] = -1;
    }
    for (i = 0; i < 5; i++) {
        D_005A63E0[i] = -1;
        D_005A6408[i] = 0;
        D_005A6418[i] = 0;
        D_005A63E8[i].x = 0;
        D_005A63E8[i].y = 0;
        D_005A63E8[i].z = 0;
        D_005A6428[i].x = 0;
        D_005A6428[i].y = 0;
        D_005A6428[i].z = 0;
        D_005A6438[i].x = 0;
        D_005A6438[i].y = 0;
        D_005A6438[i].z = 0;
    }

    /* build the start/end key list and insertion-sort it by frame */
    src = work->sortSrc;
    for (i = 0; i < scene->sortCount; i++) {
        D_005A6A20[i * 2].frame = src->start;
        D_005A6A20[i * 2].id = src->id + 1;
        D_005A6A20[i * 2 + 1].frame = src->end;
        D_005A6A20[i * 2 + 1].id = src->id + 0x65;
        src++;
    }
    D_005A6B60 = scene->sortCount * 2;
    for (k = 1; k < D_005A6B60; k++) {
        for (j = k; j > 0 && D_005A6A20[j - 1].frame > D_005A6A20[j].frame; j--) {
            tmp[0] = D_005A6A20[j].frame;
            tmp[1] = D_005A6A20[j].id;
            D_005A6A20[j].frame = D_005A6A20[j - 1].frame;
            D_005A6A20[j].id = D_005A6A20[j - 1].id;
            D_005A6A20[j - 1].frame = tmp[0];
            D_005A6A20[j - 1].id = tmp[1];
        }
    }

    D_005A6BA4 = D_005A6BA8 = -1;
    D_005A6B72 = 0;
    /* D_005A62C4, the flag byte behind the task pointer, addressed from D_005A62C0 (see the note at the top) */
    ((s8 *)&D_005A62C0)[4] = 0;
    FMAP_TaskSleepOn();
    FMAP_CameraMode(-1);
    light = (EvtSceneB3dLight *)B3D_GetLight(0);
    light->unkA = (u16)light->unkA & ~1;
    light = (EvtSceneB3dLight *)B3D_GetLight(1);
    light->unkA = (u16)light->unkA & ~1;

    /* objects: id < 10000 model, +10000 effect, +20000 cockpit model pair, +30000 particle, +40000 effect */
    obj = (EvtSceneObject *)((u8 *)D_005A62CC + scene->objectOffset);
    D_005A6348 = 0;
    D_005A63B8 = 0;
    D_005A6460 = 0;
    D_005A6BA0 = 0;
    D_005A6364 = 0;
    for (i = 0; i < scene->objectCount; i++, obj++) {
        if (obj->id < 10000) {
            D_005A62D0[D_005A6348] = FMAP_getModelHandle(obj->id);
            if (D_005A62D0[D_005A6348] < 0) {
                for (;;) {
                }
            }
            model = (EvtSceneModel *)B3D_GetModel(D_005A62D0[D_005A6348]);
            model->unk8 = 0;
            B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, obj->quat[0], obj->quat[1], obj->quat[2], obj->quat[3]);
            model->matrix->pos.x = obj->pos.x;
            model->matrix->pos.y = obj->pos.y;
            model->matrix->pos.z = obj->pos.z;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (obj->anime >= 0) {
                anime = FMAP_getAnimeHandle(obj->anime);
                model->anime = anime;
                model->unk2A = -1;
                model->animeTime = 0.0f;
                model->animeEnd = B3D_GetAnimationDuration(anime);
                model->unkE |= 3;
                model->animeSpeed = 1.0f;
                model->unk34 = 0.0f;
            } else {
                model->unkE = 1;
                model->animeTime = -1.0f;
                model->unk2A = -1;
                model->anime = -1;
            }
            D_005A6348++;
        } else if ((u16)(obj->id - 10000) < 10000) {
            EvtSceneEffect *effect;

            obj->id -= 10000;
            D_005A6368[D_005A63B8] = MEFFECT_EffectStart(obj->id);
            effect = MEFFECT_EffectGetWork(D_005A6368[D_005A63B8]);
            effect->unk2 = 0;
            effect->unk1 = 0;
            effect->pos.x = obj->pos.x;
            effect->pos.y = obj->pos.y;
            effect->pos.z = obj->pos.z;
            /* quaternion copy macro of the original (w first) */
            do {
                effect->quat[3] = obj->quat[3];
                effect->quat[0] = obj->quat[0];
                effect->quat[1] = obj->quat[1];
                effect->quat[2] = obj->quat[2];
            } while (0);
            D_005A63B8++;
        } else if ((u16)(obj->id - 20000) < 10000) {
            obj->id -= 20000;
            tmp[0] = FMAP_getModelHandle(obj->id);
            if (tmp[0] < 0) {
                for (;;) {
                }
            }
            model = (EvtSceneModel *)B3D_GetModel(tmp[0]);
            model->unk8 = 0;
            B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, obj->quat[0], obj->quat[1], obj->quat[2], obj->quat[3]);
            model->matrix->pos.x = obj->pos.x;
            model->matrix->pos.y = obj->pos.y;
            model->matrix->pos.z = obj->pos.z;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            model->unkE |= 1;
            tmp[1] = FMAP_getModelHandle(obj->id + 0x16);
            model = (EvtSceneModel *)B3D_GetModel(tmp[1]);
            if (tmp[1] < 0) {
                for (;;) {
                }
            }
            model->unk8 = 0;
            B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, obj->quat[0], obj->quat[1], obj->quat[2], obj->quat[3]);
            model->matrix->pos.x = obj->pos.x;
            model->matrix->pos.y = obj->pos.y;
            model->matrix->pos.z = obj->pos.z;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            model->unkE = 1;
            CPT_EffectInit(tmp[1], FMAP_getCokpitID(obj->id), &D_005A6468[D_005A6460]);
            CPT_StartEffectModelAnime(5, tmp[1], &D_005A6468[D_005A6460]);
            D_005A6460++;
        } else if ((u16)(obj->id - 30000) < 10000) {
            obj->id -= 30000;
            D_005A6350[D_005A6364] = FMAP_getModelHandle(obj->id);
            if (D_005A6350[D_005A6364] < 0) {
                for (;;) {
                }
            }
            particle = (EvtSceneParticle *)B3D_GetParticle(D_005A6350[D_005A6364]);
            frame = particle->clump->frame;
            B3D_QuatConvertToMatrix(&frame->modelling, obj->quat[0], obj->quat[1], obj->quat[2], obj->quat[3]);
            pos.x = obj->pos.x;
            pos.y = obj->pos.y;
            pos.z = obj->pos.z;
            frame->modelling.pos = pos;
            RwFrameUpdateObjects((B3dRwFrame *)particle->clump->frame);
            particle->unkA |= 0x11;
            if (obj->anime >= 0) {
                anime = FMAP_getAnimeHandle(obj->anime);
                particle->anime = anime;
                particle->unk1E = -1;
                particle->animeTime = 0.0f;
                particle->animeEnd = B3D_GetAnimationDuration(anime);
                particle->animeSpeed = 1.0f;
                particle->unkA |= 6;
                particle->unk28 = 0.0f;
            } else {
                particle->anime = -1;
                particle->unk1E = -1;
            }
            particle->unkC = 0;
            D_005A6364++;
        } else {
            EvtSceneEffect *effect;

            obj->id -= 40000;
            D_005A6B78[D_005A6BA0] = MEFFECT_EffectStart(obj->id);
            effect = MEFFECT_EffectGetWork(D_005A6B78[D_005A6BA0]);
            effect->unk6 = 0;
            effect->unk1 = 3;
            D_005A6BA0++;
        }
    }

    /* event camera (camera 3) */
    camData = (EvtSceneCamera *)((u8 *)D_005A62CC + scene->cameraOffset);
    camera = (EvtSceneB3dCamera *)B3D_GetCamera(3);
    B3D_QuatConvertToMatrix(camera->matrix, camData->quat[0], camData->quat[1], camData->quat[2], camData->quat[3]);
    camera->matrix->pos.x = camData->pos.x;
    camera->matrix->pos.y = camData->pos.y;
    camera->matrix->pos.z = camData->pos.z;
    B3D_MatrixUpdate(camera->matrix);
    camera->nearPlane = camData->nearPlane;
    camera->farPlane = camData->farPlane;
    B3D_AngleToViewWindow(&camera->viewX, &camera->viewY, camData->angle, 4.0f / 3.0f);
    camera->unk11 = 0;
    anime = FMAP_getAnimeHandle(camData->anime);
    camera->anime = anime;
    camera->animeTime = 0.0f;
    camera->animeEnd = B3D_GetAnimationDuration(anime);
    camera->unk2C = 0.0f;
    camera->animeSpeed = 1.0f;
    camera->flags |= 8;

    fog = (EvtSceneFog *)((u8 *)D_005A62CC + scene->fogOffset);
    if (fog->plane != camera->unk2C) {
        camera->unk50 = 0;
        if (camData->nearPlane < fog->plane && fog->plane < camData->farPlane) {
            camera->fogPlane = fog->plane;
        } else {
            for (;;) {
            }
        }
        camera->unk58 = 1.0f;
        camera->fogR = fog->r;
        camera->fogG = fog->g;
        camera->fogB = fog->b;
        camera->flags |= 0x40;
    } else {
        camera->flags &= ~0x40;
    }
    camera->flags &= ~1;

    /* scene lights, then the two default lights */
    lightData = (EvtSceneLight *)((u8 *)D_005A62CC + scene->lightOffset);
    for (i = 0; i < scene->lightCount; lightData++, i++) {
        D_005A63D8[i] = lightData->unk0;
        D_005A63C0[i] = B3D_MakeLight(lightData->kind, -1);
        if (D_005A63C0[i] < 0) {
            for (;;) {
            }
        }
        light = (EvtSceneB3dLight *)B3D_GetLight(D_005A63C0[i]);
        light->unk8 = 0;
        light->r = lightData->r;
        light->g = lightData->g;
        light->b = lightData->b;
        light->a = 0xFF;
        if (lightData->kind > 0) {
            if (lightData->kind == 2) {
                light->matrix->pos.x = lightData->unk18;
                light->matrix->pos.y = lightData->unk1C;
                light->matrix->pos.z = lightData->unk20;
            } else {
                B3D_QuatConvertToMatrix(light->matrix, lightData->unk18, lightData->unk1C, lightData->unk20, lightData->unk24);
            }
            if (lightData->kind == 2) {
                light->unk10 = lightData->unk2C;
            } else {
                light->unk10 = 0.0f;
            }
            if (lightData->kind >= 2) {
                light->unkC = lightData->unk28;
            } else {
                light->unkC = 0.0f;
            }
        }
        light->unkA |= 7;
        if (lightData->model >= 0) {
            tmp[0] = FMAP_getModelHandle(lightData->model);
            light->unk20 = tmp[0];
            light->unk24 = lightData->unk6;
            light->func = func_0051E988;
        }
    }

    if (scene->unk10 > 0) {
        for (i = 0; i < 2; i += 2) {
            D_005A6458[i] = B3D_MakeLight(0, 0x10);
            if (D_005A6458[i] < 0) {
                for (;;) {
                }
            }
            light = (EvtSceneB3dLight *)B3D_GetLight(D_005A6458[i]);
            light->unk8 = 0;
            light->r = D_00586758[0];
            light->g = D_00586758[1];
            light->b = D_00586758[2];
            light->unkA = 0;
            D_005A6458[i + 1] = B3D_MakeLight(1, 0x11);
            if (D_005A6458[i + 1] < 0) {
                for (;;) {
                }
            }
            light = (EvtSceneB3dLight *)B3D_GetLight(D_005A6458[i + 1]);
            light->unk8 = 0;
            light->r = D_00586760[0];
            light->g = D_00586760[1];
            light->b = D_00586760[2];
            B3D_QuatConvertToMatrix(light->matrix, D_00586768[0], D_00586768[1], D_00586768[2], D_00586768[3]);
            light->unkA = 0;
        }
    }

    /* the first command in 0x49..0x8A decides whether the scene waits */
    cmd = (EvtSceneCommand *)((u8 *)D_005A62CC + scene->commandOffset);
    for (i = 0; i < (s16)scene->commandCount; cmd++, i++) {
        if (cmd->code >= 0x49 && cmd->code < 0x8B) {
            D_005A6BA8 = cmd->code;
            if (func_0051EB10(cmd->code) != 0) {
                work->unk26 = 1;
            }
            break;
        }
    }
    if (D_005A6BA8 == -1) {
        work->unk26 = 1;
    }
    func_0051DFE8(scene);
    return 0;
}
