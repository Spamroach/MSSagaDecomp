#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; u8 padE[2]; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern s32 func_0051EB10(s32 code);
extern void func_0051D740(EvtScene *scene, EvtSceneWork *work);
extern s32 func_0051D9E8(EvtScene *scene, EvtSceneWork *work);
extern void func_0051DBC8(EvtScene *scene, EvtSceneWork *work);
extern void func_0051DE48(EvtScene *scene, EvtSceneWork *work);
extern void func_0051DEF8(EvtScene *scene, EvtSceneWork *work, s32 *handle);
extern void func_0051E0F0(EvtScene *scene, EvtSceneWork *work);
extern void func_0051E288(EvtScene *scene, EvtSceneWork *work);
extern void func_0051E500(EvtScene *scene, EvtSceneWork *work);
extern void func_0051E5C8(EvtScene *scene, EvtSceneWork *work);
extern void func_0051EA90(s32 handle);
extern void func_0051EB68(EvtScene *scene, EvtSceneWork *work);
extern void func_0051F1F0(void);
extern void FMAP_TaskDispOff(void);
extern void FMAP_TaskDispOn(void);
extern void FMAP_TaskSleepOff(void);
extern void FMAP_CameraMode(s32 mode);
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern void MEFFECT_EffectDel(s32 handle);
extern void CPT_StopEffectModelAnime(s32 slot);
extern void EVMF_DelMsg(s32 mode);
extern void ESEF_ScreenEffectStop(s32 id);
extern s32 D_00586750;
extern Task *D_005A62C0;
extern s8 D_005A62C4;
extern EvtScene *D_005A62CC;
extern s32 D_005A62D0[];
extern s8 D_005A6348;
extern s32 D_005A6350[];
extern s8 D_005A6364;
extern s32 D_005A6368[];
extern s8 D_005A63B8;
extern s32 D_005A63C0[5];
extern s32 D_005A6458[];
extern s32 D_005A6B78[];
extern s32 D_005A6BA0;
extern s32 D_005A6BA4;
extern s32 D_005A6BA8;
/* code */
/* Event scene task: waits for the scene's stream, runs the scene frame by frame, then tears it down and gives control back to the field. */
void func_0051D180(Task *task)
{
    EvtSceneWork *work;
    EvtScene *scene;
    B3dCamera *camera;
    B3dModel *model;
    B3dLightSlot *light;
    s32 handle;
    s32 stat;
    s32 i;

    work = (EvtSceneWork *)D_005A62C0->state;
    scene = D_005A62CC;
    if (work->unk26 == 0) {
        if (func_0051EB10(D_005A6BA8) != 0) {
            work->unk26 = 1;
        }
        return;
    }
    if (work->unk26 == 1 && D_005A6BA8 >= 0) {
        if (SNDDRV_IsReadyPlayStart(D_005A6BA8) != 0) {
            work->unk26 = 2;
        }
        return;
    }
    func_0051EB68(scene, work);
    if (work->unk26 == 3) {
        if (func_0051D9E8(scene, work) != 0) {
            work->unk26 = 4;
        }
        return;
    }
    if (D_00586750 == 1) {
        return;
    }
    if ((u16)work->unk1C == 0) {
        camera = B3D_GetCamera(3);
        camera->unk20 |= 1;
        FMAP_TaskDispOn();
    }
    if ((u16)work->unk1C < scene->unk8) {
        func_0051D740(scene, work);
        func_0051DBC8(scene, work);
        func_0051DE48(scene, work);
        handle = -1;
        func_0051DEF8(scene, work, &handle);
        func_0051EA90(handle);
        func_0051E0F0(scene, work);
        func_0051E288(scene, work);
        func_0051E500(scene, work);
        func_0051E5C8(scene, work);
    } else if ((u16)work->unk1C == scene->unk8) {
        for (i = 0; i < D_005A6364; i++) {
            B3D_GetParticle(D_005A6350[i])->unkA = 0;
        }
        for (i = 0; i < D_005A63B8; i++) {
            MEFFECT_EffectGetWork(D_005A6368[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_005A6BA0; i++) {
            MEFFECT_EffectGetWork(D_005A6B78[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_005A6348; i++) {
            model = B3D_GetModel(D_005A62D0[i]);
            model->unk2A = -1;
            model->unk28 = -1;
            model->unkE = (u16)model->unkE & 0xFFFD;
        }
        camera = B3D_GetCamera(3);
        camera->unk22 = -1;
        camera->unk20 &= ~8;
        CPT_StopEffectModelAnime(5);
        EVMF_DelMsg(1);
        ESEF_ScreenEffectStop(-1);
        for (i = 0x1F; i < 0x32; i++) {
            ESEF_ScreenEffectStop(i);
        }
        func_0051F1F0();
        FMAP_TaskDispOff();
        if (D_005A6BA4 >= 0) {
            SNDDRV_StopSound(D_005A6BA4);
        }
        if (D_005A6BA8 >= 0) {
            SNDDRV_StopSound(D_005A6BA8);
        }
        work->unk27 = 1;
    } else if (work->unk27 != 0) {
        for (i = 0; i < D_005A63B8; i++) {
            if (D_005A6368[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_005A6368[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_005A6368[i]);
                D_005A6368[i] = -1;
            }
        }
        for (i = 0; i < D_005A6BA0; i++) {
            if (D_005A6B78[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_005A6B78[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_005A6B78[i]);
                D_005A6B78[i] = -1;
            }
        }
        if (D_005A6BA4 >= 0) {
            stat = SNDDRV_GetStat(D_005A6BA4);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_005A6BA4 = -1;
        }
        if (D_005A6BA8 >= 0) {
            stat = SNDDRV_GetStat(D_005A6BA8);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_005A6BA8 = -1;
        }
        for (i = 0; i < scene->lightCount; i++) {
            if (D_005A63C0[i] >= 0) {
                B3D_DelLight(D_005A63C0[i]);
                D_005A63C0[i] = -1;
            }
        }
        if (scene->unk10 > 0) {
            for (i = 0; i < 2; i++) {
                B3D_DelLight(D_005A6458[i]);
            }
        }
        FMAP_CameraMode(0);
        light = B3D_GetLight(0);
        light->unkA |= 1;
        light = B3D_GetLight(1);
        light->unkA |= 1;
        FMAP_TaskSleepOff();
        SYS_DelTask(D_005A62C0);
        D_005A62C0 = NULL;
        D_005A62C4 = 1;
        D_00586750 = 0;
        return;
    }
    if ((u16)work->unk1C <= 0xFFFE) {
        work->unk1C++;
    }
}
