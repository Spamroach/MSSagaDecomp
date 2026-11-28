#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; u8 padE[2]; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern s32 func_0051D9E8(EvtScene *scene, EvtSceneWork *work);
extern void func_0051DD78(EvtScene *scene, EvtSceneWork *work);
extern void func_0051E040(EvtScene *scene, EvtSceneWork *work);
extern void func_0051F128(void);
extern void func_0051F1F0(void);
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern s32 ESEF_ScreenEffectQuery(s32 id);
extern void ESEF_ScreenEffectPause(s32 id, s32 pause);
extern void CPT_PauseOnEffectModelAnime(void);
extern void CPT_PauseOffEffectModelAnime(void);
extern s32 D_00586750;
extern s32 D_005A6350[];
extern s8 D_005A6364;
extern s32 D_005A6368[];
extern s8 D_005A63B8;
extern s32 D_005A6BA4;
extern s32 D_005A6BA8;
/* code */
/* Event scene pause: START pauses sounds, particles, effects and screen effects and shows the pause panel; while paused, triangle skips the scene and circle resumes it. */
void func_0051EB68(EvtScene *scene, EvtSceneWork *work)
{
    s32 i;
    s32 camera;
    B3dParticle *particle;

    if ((u16)work->unk1C < 30) {
        return;
    }
    if (scene->unk8 - 30 < (u16)work->unk1C) {
        return;
    }
    if (work->unk27 != 0) {
        return;
    }
    if (D_00586750 == 0) {
        if (!(sys_padTrig[0] & 0x800)) {
            return;
        }
        if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 1);
        }
        if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 1);
        }
        if (D_005A6BA4 >= 0) {
            SNDDRVN_StreamPause(D_005A6BA4, 1);
        }
        if (D_005A6BA8 >= 0) {
            SNDDRVN_StreamPause(D_005A6BA8, 1);
        }
        for (i = 0; i < D_005A6364; i++) {
            particle = B3D_GetParticle(D_005A6350[i]);
            particle->unkA = (u16)particle->unkA & ~0x10;
        }
        for (i = 0; i < D_005A63B8; i++) {
            MEFFECT_EffectGetWork(D_005A6368[i])->unk0 = 2;
        }
        for (i = 0; i < 19; i++) {
            if (ESEF_ScreenEffectQuery(i) != 0) {
                ESEF_ScreenEffectPause(i, 1);
            }
        }
        CPT_PauseOnEffectModelAnime();
        D_00586750 = 1;
        func_0051F128();
    } else if (D_00586750 == 1) {
        if (sys_padTrig[0] & 0x10) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_005A6BA4 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA4, 0);
            }
            if (D_005A6BA8 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA8, 0);
                SNDDRV_SetVolume(D_005A6BA8, 0);
            }
            func_0051E040(scene, work);
            if (func_0051D9E8(scene, work) != 0) {
                work->unk26 = 4;
            } else {
                work->unk26 = 3;
            }
            for (i = 0; i < D_005A6364; i++) {
                particle = B3D_GetParticle(D_005A6350[i]);
                particle->unkA = (u16)particle->unkA & ~0x10;
            }
            CPT_PauseOffEffectModelAnime();
            func_0051DD78(scene, work);
            work->unk1C = scene->unk8;
            D_00586750 = 2;
        } else if (sys_padTrig[0] & 0x20) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_005A6BA4 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA4, 0);
            }
            if (D_005A6BA8 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA8, 0);
            }
            for (i = 0; i < D_005A6364; i++) {
                particle = B3D_GetParticle(D_005A6350[i]);
                particle->unkA |= 0x10;
            }
            for (i = 0; i < D_005A63B8; i++) {
                MEFFECT_EffectGetWork(D_005A6368[i])->unk0 = 1;
            }
            for (i = 0; i < 19; i++) {
                if (ESEF_ScreenEffectQuery(i) != 0) {
                    ESEF_ScreenEffectPause(i, 0);
                }
            }
            CPT_PauseOffEffectModelAnime();
            func_0051F1F0();
            D_00586750 = 0;
            return;
        }
        FSF_SetDispArea(0xD4, 0xC8, 0xC6, 0x2C, 0);
        FSF_SetFont(0);
        FSF_FlagOn(0x400);
        FSF_SetPriority(0xFE);
        camera = FSF_ChangeCamera(0x17);
        FSF_Print("\202\157\202\140\202\164\202\162\202\144\n"); /* "PAUSE" (full-width) */
        FSF_ChangeCamera(camera);
        FSF_SetFont(1);
        FSF_SetDispArea(0xB8, 0xF0, 0xC6, 0x2C, 0);
        FSF_FlagOn(0x400);
        FSF_SetPriority(0xFE);
        camera = FSF_ChangeCamera(0x17);
        FSF_Print("<CL=$5ed991>\201\242</CL> button\201\106SKIP\n"); /* triangle: SKIP */
        FSF_Print("<CL=$E02020>\201\233</CL> button\201\106CONTINUE\n"); /* circle: CONTINUE */
        FSF_ChangeCamera(camera);
    }
}
