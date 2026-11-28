#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtScene { s32 id; u8 pad4[4]; s16 unk8; s16 objectCount; s16 lightCount; s16 lightFadeCount; s16 unk10; s16 messageCount; u8 pad14[2]; s16 sortCount; s16 soundCount; u16 commandCount; u8 pad1C[4]; s32 cameraOffset; s32 fogOffset; s32 objectOffset; s32 lightOffset; s32 unk30; s32 unk34; s32 unk38; u8 pad3C[4]; s32 sortOffset; s32 unk44; s32 commandOffset; s32 unk4C; } EvtScene;
typedef struct EvtSceneCommand { u16 code; s16 frame; s16 type; s16 unk6; s16 unk8; s16 unkA; } EvtSceneCommand;
typedef struct EvtSceneSortSrc { s16 start; s16 end; s16 id; s16 pad6; } EvtSceneSortSrc;
typedef struct EvtSceneWork { EvtSceneCommand *command; void *unk4; void *unk8; EvtSceneSortSrc *sortSrc; void *unk10; void *unk14; void *unk18; s16 unk1C; s8 unk1E; s8 unk1F; s8 unk20; s8 unk21; s8 unk22; s8 unk23; s8 unk24; s8 unk25; s8 unk26; s8 unk27; } EvtSceneWork;
typedef struct EvtSceneLightSwitch { s16 unk0; s16 start; s16 end; s16 unk6; } EvtSceneLightSwitch;
extern s32 D_005A63C0[5];
extern s32 D_005A6458[];
/* code */
/* Swaps between the scene's own lights and the two default lights during the light-switch periods that start or end at the current frame. */
void func_0051E0F0(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneLightSwitch *sw;
    B3dLightSlot *light;
    s32 state;
    s32 i;

    state = 0;
    while (work->unk22 < scene->unk10) {
        sw = work->unk10;
        if ((u16)work->unk1C == sw->start && state == 0) {
            for (i = 0; i < 5; i++) {
                if (D_005A63C0[i] >= 0) {
                    light = B3D_GetLight(D_005A63C0[i]);
                    light->unkA = (u16)light->unkA & 0xFFFE;
                }
            }
            for (i = 0; i < 2; i++) {
                if (D_005A6458[i] >= 0) {
                    light = B3D_GetLight(D_005A6458[i]);
                    light->unkA |= 7;
                }
            }
            state = 1;
            continue;
        }
        if ((u16)work->unk1C != sw->end) {
            break;
        }
        for (i = 0; i < 2; i++) {
            if (D_005A6458[i] >= 0) {
                light = B3D_GetLight(D_005A6458[i]);
                light->unkA = (u16)light->unkA & 0xFFFE;
            }
        }
        for (i = 0; i < 5; i++) {
            if (D_005A63C0[i] >= 0) {
                light = B3D_GetLight(D_005A63C0[i]);
                light->unkA |= 7;
            }
        }
        state = 2;
        work->unk10 = (EvtSceneLightSwitch *)work->unk10 + 1;
        work->unk22++;
    }
}
